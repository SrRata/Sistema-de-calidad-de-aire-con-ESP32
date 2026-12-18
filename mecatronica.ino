#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "mpu.h"
#include "config.h"
#include "rutinas.h"
#include "info_pantalla.h"
#include "bme680.h"
#include "mq2.h"
#include "control_wifi.h"
#include "supabase.h"


Adafruit_SSD1306 display(
  OLED_ANCHO,
  OLED_ALTO,
  &Wire,
  OLED_RESET);

void setup() {
  //Iniciar comunicacion a 115200 baudios
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);
  inicializar_wifi();
  inicializar_debug();
  inicializar_supabase();
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_OJOS_DIRECCION)) {
    Serial.println("Error al iniciar OLED");
    while (true)
      ;
  }
  iniciar_sensor_bme680();
  iniciar_mpu();
  inicializar_mq2();
  rutina_iniciar_sistema();
}

int mostrar_pantalla = 0;

void loop() {
  procesar_wifi();
  procesar_supabase();
  // procesar_debug();

  if (hubo_golpe()) {
    mostrar_pantalla++;
    if (mostrar_pantalla > 4) {
      mostrar_pantalla = 0;
    }
  }

  switch (mostrar_pantalla) {

    case 0:
      rutina_tranquilo();
      break;

    case 1:
      dibujar_info_1();
      break;

    case 2:
      dibujar_info_2();
      break;
    case 3:
      dibujar_info_3();
      break;
    case 4:
      dibujar_info_4();
      break;
  }
  // rutina_sueno_progresivo();
  // rutina_despertar_golpeteo();
  // rutina_mareo_golpes();
  // rutina_tiritar_corto();
  // modo_calor_activo();
  // modo_frio_activo();
  // rutina_aire_viciado();
  // rutina_alerta_gas();

  actualizar_sensor_bme680();
  actualizar_mq2();
  if (mq2_alarma_activa()) {
    debug_mq2();
  }
}
