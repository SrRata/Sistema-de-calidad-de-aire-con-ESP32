#include <Arduino.h>
#include "Config.h"
#include "mq2.h"
#include "control_wifi.h"
#include "datos_sensores.h"


// =====================================================
// VARIABLES INTERNAS DEL MQ-2
// =====================================================

static unsigned long tiempoInicioDeteccion = 0;
static unsigned long tiempoUltimaLectura = 0;

static bool deteccionEnCurso = false;
static bool alarmaActiva = false;


// =====================================================
// INICIALIZAR MQ-2
// =====================================================

void inicializar_mq2() {

  pinMode(MQ2_PIN, INPUT);
  pinMode(PIN_LED_ALERTA, OUTPUT);

  digitalWrite(PIN_LED_ALERTA, LOW);

  tiempoInicioDeteccion = 0;
  tiempoUltimaLectura = 0;

  deteccionEnCurso = false;
  alarmaActiva = false;
}


// =====================================================
// DEPURACIÓN
// =====================================================

void debug_mq2() {
  debug_wifi("MQ-2: ALARMA ACTIVA");
}


// =====================================================
// ACTUALIZAR MQ-2
// =====================================================

void actualizar_mq2() {

  unsigned long ahora = millis();

  // Control del intervalo de lectura
  if (ahora - tiempoUltimaLectura < INTERVALO_LECTURA_MQ2)
    return;

  tiempoUltimaLectura = ahora;

  int lectura = digitalRead(MQ2_PIN);

  // =========================================
  // DETECCIÓN DE GAS
  // =========================================

  if (lectura == LOW) {

    // Primera detección
    if (!deteccionEnCurso) {

      deteccionEnCurso = true;
      tiempoInicioDeteccion = ahora;

      debug_wifi("Posible presencia de gas...");
      debug_wifi("Verificando durante 2 segundos...");
    }

    // Confirmación de alarma
    if (!alarmaActiva && ahora - tiempoInicioDeteccion >= TIEMPO_CONFIRMACION_MQ2) {

      alarmaActiva = true;
      datos_gases.mq2 = true;

      digitalWrite(PIN_LED_ALERTA, HIGH);

      debug_wifi("¡ALERTA CONFIRMADA!");
      debug_wifi("Presencia de gas detectada.");
    }
  }

  // =========================================
  // AIRE LIMPIO
  // =========================================

  else {

    if (deteccionEnCurso) {

      deteccionEnCurso = false;
      tiempoInicioDeteccion = 0;

      if (alarmaActiva) {

        alarmaActiva = false;
        datos_gases.mq2 = false;

        digitalWrite(PIN_LED_ALERTA, LOW);

        debug_wifi("Aire limpio nuevamente.");
        debug_wifi("Alarma desactivada.");
      }

      else {

        debug_wifi("Falsa alarma descartada.");
      }
    }
  }
}

bool mq2_alarma_activa() {
  return alarmaActiva;
}
