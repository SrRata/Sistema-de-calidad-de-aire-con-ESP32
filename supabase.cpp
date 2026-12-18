
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "supabase.h"
#include "control_wifi.h"
#include "datos_sensores.h"

// ==========================================
// CONFIGURACION SUPABASE
// ==========================================

const char* SUPABASE_URL =
  "https://zypljwkpiudjackeoacs.supabase.co/functions/v1/hello-world";

const char* DEVICE_TOKEN = "AF5aDzlJP8StqwnO63VN0d9HO1uM2280";

const char* ID_DISPOSITIVO = "AIRBOT-001";

const unsigned long INTERVALO_ENVIO = 10000;

unsigned long ultimo_envio = 0;

// ==========================================
// INICIALIZAR MODULO
// ==========================================

void inicializar_supabase() {

  Serial.println();
  Serial.println("=== AIRBOT SUPABASE ===");

  Serial.println("Modulo Supabase inicializado.");
  Serial.println("Intervalo de envio: 10 segundos");
}

// ==========================================
// CONSTRUIR Y ENVIAR JSON
// ==========================================

void enviar_datos_supabase() {

  if (!wifi_conectado()) {
    Serial.println("Supabase: WiFi desconectado.");
    return;
  }

  WiFiClientSecure cliente;
  cliente.setInsecure();

  HTTPClient https;

  if (!https.begin(cliente, SUPABASE_URL)) {
    Serial.println("Error al iniciar HTTPS.");
    return;
  }

  https.addHeader("Content-Type", "application/json");
  https.addHeader("x-device-token", DEVICE_TOKEN);


  String json = "{";

  json += "\"id_dispositivo\":\"AIRBOT-001\",";

  json += "\"iaq\":" + String(datos_ambientales.iaq, 2) + ",";
  json += "\"co2_equivalente\":" + String(datos_ambientales.co2_equivalente, 2) + ",";
  json += "\"cov_equivalentes\":" + String(datos_ambientales.voc_equivalente, 2) + ",";

  json += "\"temperatura\":" + String(datos_ambientales.temperatura, 2) + ",";
  json += "\"humedad\":" + String(datos_ambientales.humedad, 2) + ",";
  json += "\"presion\":" + String(datos_ambientales.presion, 2) + ",";
  json += "\"altitud\":" + String(datos_ambientales.altitud, 2) + ",";
  json += "\"resistencia_gas_kohm\":" + String(datos_ambientales.resistencia_gas, 2) + ",";
  json += "\"mq7_ppm\":" + String(datos_gases.mq7, 2) + ",";
  json += "\"mq2_alerta\":" + String(datos_gases.mq2 ? "true" : "false");
  json += "}";


  Serial.println();
  Serial.println("Enviando datos a Supabase:");

  Serial.println(json);

  int codigo_http = https.POST(json);

  Serial.print("Codigo HTTP: ");
  Serial.println(codigo_http);

  if (codigo_http > 0) {

    Serial.println("Respuesta del servidor:");

    Serial.println(https.getString());

  } else {

    Serial.print("Error HTTPS: ");
    Serial.println(https.errorToString(codigo_http));
  }

  https.end();
}

// ==========================================
// PROCESAR ENVIO PERIODICO
// ==========================================

void procesar_supabase() {

  unsigned long ahora = millis();

  if (ahora - ultimo_envio >= INTERVALO_ENVIO) {

    ultimo_envio = ahora;

    enviar_datos_supabase();
  }
}
