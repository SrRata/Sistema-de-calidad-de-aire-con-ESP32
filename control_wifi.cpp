#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WiFiServer.h>
#include <WiFiClient.h>
#include "control_wifi.h"

// =====================================================
// GESTOR WIFI
// =====================================================

static WiFiManager gestor_wifi;


// Servidor TCP para depuración
WiFiServer servidor_debug(23);
WiFiClient cliente_debug;

bool debug_iniciado = false;

// =====================================================
// INICIALIZAR WIFI
// =====================================================

void inicializar_wifi() {

  Serial.println("Iniciando sistema WiFi AIRBOT...");

  // Configuración no bloqueante
  gestor_wifi.setConfigPortalBlocking(false);

  // Nombre y contraseña del punto de acceso
  bool conectado = gestor_wifi.autoConnect(
    "AIRBOT_CONFIG",
    "Airbot1234");

  if (conectado) {

    Serial.println("WiFi conectado correctamente.");
    Serial.println(WiFi.localIP());
  }

  else {

    Serial.println("No hay conexion WiFi.");
    Serial.println("Punto de acceso AIRBOT_CONFIG iniciado.");
  }
}


// =====================================================
// PROCESAR WIFI
// =====================================================

void procesar_wifi() {

  // Atiende el portal de configuración
  gestor_wifi.process();
}


// =====================================================
// CONSULTAR CONEXION
// =====================================================

bool wifi_conectado() {

  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  return false;
}


void inicializar_debug() {
  servidor_debug.begin();
  servidor_debug.setNoDelay(true);

  debug_iniciado = true;

  Serial.println("Servidor DEBUG iniciado en puerto 23");
}

void procesar_debug() {

  if (!debug_iniciado || !wifi_conectado()) {
    return;
  }

  // Comprobar nuevas conexiones
  if (!cliente_debug || !cliente_debug.connected()) {

    if (cliente_debug) {
      cliente_debug.stop();
    }

    WiFiClient nuevo_cliente = servidor_debug.accept();

    if (nuevo_cliente) {
      cliente_debug = nuevo_cliente;

      cliente_debug.println("=== AIRBOT DEBUG ===");

      Serial.println("Cliente DEBUG conectado");
    }
  }
}

void debug_wifi(const String &mensaje) {

  if (cliente_debug && cliente_debug.connected()) {
    cliente_debug.println(mensaje);
  }
}