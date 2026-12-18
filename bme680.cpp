// ==========================================
// PARA LECTURA E INTERPRETACION DE VALORES SE USA EL ALGORITMO DE BSEC (Bosch Sensortec Environmental Cluster),
// CON ESTO SE PROCESAN VALORES CRUDOS Y SE INTERPRETAN DATOS COMO IAQ Y ESTIMACIONES DE CO2.
// IMPORTANTES PARA EL PROYECTO DADO QUE SENSORES ESPECIFICOS DE ESTOS VALORES SON ALTAMENTE CAROS.
// ADEMAS ES ADAPTATIVO YA QUE APROVECHA LOS PROPIOS VALORES DE TEMPERATURA Y HUMEDAD PARA CALIBRAR Y PROPORCIONAR MEJORES MEDICIONES.
// ESTE CODIGO TAMBIEN ESTA ELABORADO CON AYUDA DE IA
// ==========================================

#include <math.h>
#include "bsec.h"
#include "datos_sensores.h"
#include <Preferences.h>  // Libreria para guardar datos en la memoria del ESP32

Bsec iaqSensor;            // Instanciar el objeto para trabajar con el algoritmo BSEC
Preferences memoria_bsec;  // Instanciar el objeto para trabajar con Preferences

// ==========================================
// GESTION Y GUARDADO DE REFERENCIAS BSEC (CADA 6 HORAS)
// ==========================================
uint8_t estado_bsec[BSEC_MAX_STATE_BLOB_SIZE] = { 0 };
constexpr unsigned long INTERVALO_GUARDADO_BSEC = 6UL * 60UL * 60UL * 1000UL;
bool estado_bsec_guardado = false;
unsigned long ultimo_guardado_bsec = 0;

// DECLARACION DE FUNCIONES
bool cargar_estado_bsec();
void guardar_estado_bsec();

// Configuración de las salidas que necesitamos.
bsec_virtual_sensor_t sensores_bsec[] = {
  BSEC_OUTPUT_IAQ,
  BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE,
  BSEC_OUTPUT_RAW_PRESSURE,
  BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY,
  BSEC_OUTPUT_RAW_GAS,
  BSEC_OUTPUT_CO2_EQUIVALENT,
  BSEC_OUTPUT_BREATH_VOC_EQUIVALENT,
  BSEC_OUTPUT_STABILIZATION_STATUS,
  BSEC_OUTPUT_RUN_IN_STATUS
};

bool cargar_estado_bsec() {
  if (!memoria_bsec.begin("airbot-bsec", false)) {
    Serial.println("Error memoria BSEC");
    return false;
  }

  size_t longitud = memoria_bsec.getBytesLength("estado");

  if (longitud != BSEC_MAX_STATE_BLOB_SIZE) {
    Serial.println("No existe valores de BSEC guardado");
    return false;
  }

  size_t bytes_leidos = memoria_bsec.getBytes(
    "estado",
    estado_bsec,
    BSEC_MAX_STATE_BLOB_SIZE);

  if (bytes_leidos != BSEC_MAX_STATE_BLOB_SIZE) {
    Serial.println("Error al recuperar toda la memoria BSEC");
    return false;
  }

  iaqSensor.setState(estado_bsec);

  if (iaqSensor.bsecStatus < BSEC_OK) {
    Serial.print("Error al restaurar memoria BSEC: ");
    Serial.println(iaqSensor.bsecStatus);
    return false;
  }

  estado_bsec_guardado = true;
  Serial.println("Memoria BSEC recuperada correctamente");
  return true;
}

void guardar_estado_bsec() {
  iaqSensor.getState(estado_bsec);

  if (iaqSensor.bsecStatus < BSEC_OK) {
    Serial.print("Error al obtener estado BSEC: ");
    Serial.println(iaqSensor.bsecStatus);
    return;
  }

  size_t bytes_guardados = memoria_bsec.putBytes(
    "estado",
    estado_bsec,
    BSEC_MAX_STATE_BLOB_SIZE);

  if (bytes_guardados != BSEC_MAX_STATE_BLOB_SIZE) {
    Serial.println("Error al guardar estado BSEC");
    return;
  }

  estado_bsec_guardado = true;
  ultimo_guardado_bsec = millis();

  Serial.println("Estado BSEC guardado correctamente");
}

// PARA DEBUG
void mostrar_datos_bme680_consola() {
  Serial.println("------------------------------");
  Serial.print("Temperatura: ");
  Serial.print(datos_ambientales.temperatura);
  Serial.println(" °C");
  Serial.print("Humedad: ");
  Serial.print(datos_ambientales.humedad);
  Serial.println(" %");
  Serial.print("Presion: ");
  Serial.print(datos_ambientales.presion);
  Serial.println(" hPa");
  Serial.print("Altitud: ");
  Serial.print(datos_ambientales.altitud);
  Serial.println(" m");
  Serial.print("Resistencia del gas: ");
  Serial.print(datos_ambientales.resistencia_gas);
  Serial.println(" kOhm");
  Serial.print("IAQ: ");
  Serial.println(datos_ambientales.iaq);
  Serial.print("Precision IAQ: ");
  Serial.println(datos_ambientales.precision_iaq);
  Serial.print("CO2 equivalente (eCO2): ");
  Serial.print(datos_ambientales.co2_equivalente);
  Serial.println(" ppm");
  Serial.print("Precision eCO2: ");
  Serial.println(datos_ambientales.precision_co2);
  Serial.print("COV equivalente (bVOC): ");
  Serial.print(datos_ambientales.voc_equivalente);
  Serial.println(" ppm");
  Serial.print("Precision bVOC: ");
  Serial.println(datos_ambientales.precision_voc);
  // ------------------------------------------

  Serial.print("Estabilizacion: ");
  Serial.println(datos_ambientales.estado_estabilizacion);
  Serial.print("Run-in: ");
  Serial.println(datos_ambientales.estado_run_in);
  Serial.print("IAQ confiable: ");
  Serial.println(datos_ambientales.iaq_confiable ? "SI" : "NO");
  Serial.println("------------------------------");
}

bool iniciar_sensor_bme680() {
  datos_ambientales.disponible = false;
  datos_ambientales.iaq_confiable = false;

  // INICIAR COMUNICACION I2C DIRECCION 0x77
  iaqSensor.begin(BME68X_I2C_ADDR_HIGH, Wire);

  // VALIDAR QUE TODO ESTE CORRECTO
  if (iaqSensor.bsecStatus < BSEC_OK || iaqSensor.bme68xStatus < BME68X_OK) {
    Serial.println("Error al iniciar BSEC o BME680");
    Serial.print("BSEC: ");
    Serial.println(iaqSensor.bsecStatus);
    Serial.print("BME680: ");
    Serial.println(iaqSensor.bme68xStatus);
    return false;
  }

  if (cargar_estado_bsec()) {
    Serial.println("BSEC cargo memoria");
  } else {
    Serial.println("BSEC iniciara sin memoria");
  }

  // SOLICITAR LAS LECTURAS (Corregido: iaqSensor)
  iaqSensor.updateSubscription(
    sensores_bsec,
    sizeof(sensores_bsec) / sizeof(sensores_bsec[0]),
    BSEC_SAMPLE_RATE_LP);

  if (iaqSensor.bsecStatus < BSEC_OK || iaqSensor.bme68xStatus < BME68X_OK) {
    Serial.println("Error al configurar las salidas BSEC");
    Serial.print("BSEC: ");
    Serial.println(iaqSensor.bsecStatus);
    Serial.print("BME680: ");
    Serial.println(iaqSensor.bme68xStatus);
    return false;
  }

  Serial.println("BME680 iniciado mediante BSEC");
  return true;
}

bool actualizar_sensor_bme680() {
  // BSEC controla internamente cuándo corresponde una medición.
  if (iaqSensor.run()) {
    // IAQ y precisión proporcionados por BSEC.
    datos_ambientales.iaq = iaqSensor.iaq;
    datos_ambientales.precision_iaq = iaqSensor.iaqAccuracy;

    // --- LECTURAS DE CO2 Y COV ---
    datos_ambientales.co2_equivalente = iaqSensor.co2Equivalent;
    datos_ambientales.precision_co2 = iaqSensor.co2Accuracy;
    datos_ambientales.voc_equivalente = iaqSensor.breathVocEquivalent;
    datos_ambientales.precision_voc = iaqSensor.breathVocAccuracy;

    // ------------------------------------

    datos_ambientales.estado_estabilizacion = iaqSensor.stabStatus;
    datos_ambientales.estado_run_in = iaqSensor.runInStatus;

    // Lecturas ambientales
    datos_ambientales.temperatura = iaqSensor.temperature;
    datos_ambientales.humedad = iaqSensor.humidity;

    // BSEC entrega la presión en Pa; guardamos el valor en hPa.
    datos_ambientales.presion = iaqSensor.pressure / 100.0f;

    // Resistencia del gas: convertimos de ohmios a kiloohmios.
    datos_ambientales.resistencia_gas = iaqSensor.gasResistance / 1000.0f;

    // Calcular altitud aproximada a partir de la presión mediante fórmula física.
    datos_ambientales.altitud = 44330.0f * (1.0f - powf(datos_ambientales.presion / 1013.25f, 0.1903f));

    // El IAQ se considera suficientemente confiable desde precisión 2.
    datos_ambientales.iaq_confiable = datos_ambientales.precision_iaq >= 2;
    datos_ambientales.disponible = true;

    // Guardar el estado cuando BSEC alcance precisión 3.
    // Después, actualizarlo cada seis horas.

    // Mejora sugerida en actualizar_sensor_bme680():
    if (!estado_bsec_guardado && datos_ambientales.precision_iaq >= 3) {
      guardar_estado_bsec();
    } else if (estado_bsec_guardado && datos_ambientales.precision_iaq >= 2 && (millis() - ultimo_guardado_bsec >= INTERVALO_GUARDADO_BSEC)) {
      guardar_estado_bsec();
    }

    // Corregido: nombre completo de la función de consola
    mostrar_datos_bme680_consola();
    return true;
  }

  // Si no hay una lectura nueva, comprobar posibles errores.
  if (iaqSensor.bsecStatus < BSEC_OK || iaqSensor.bme68xStatus < BME68X_OK) {
    datos_ambientales.disponible = false;
    datos_ambientales.iaq_confiable = false;
    Serial.println("Error durante la lectura de BSEC/BME680");
  }

  return false;
}
