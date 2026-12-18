#ifndef INFO_PANTALLA_H
#define INFO_PANTALLA_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <datos_sensores.h>

extern Adafruit_SSD1306 display;
void dibujar_info_1(float temperatura = datos_ambientales.temperatura, float humedad = datos_ambientales.humedad, int iaq = datos_ambientales.iaq);
void dibujar_info_2(float presion = datos_ambientales.presion, float altitud = datos_ambientales.altitud);
void dibujar_info_3(float eco2 = datos_ambientales.co2_equivalente, float co = datos_gases.mq7);
void dibujar_info_4(float avoc = datos_ambientales.voc_equivalente);

#endif
