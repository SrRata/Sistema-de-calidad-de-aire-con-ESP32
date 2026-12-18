// ==========================================
// DEFINIR ESTRUCTURAS (SIMILAR A DEFINIR TIPOS DE DATOS EN TYPESCRIP)
// ==========================================

#ifndef AIRBOT_DATOS_SENSORES_H
#define AIRBOT_DATOS_SENSORES_H

#include <Arduino.h>

// Datos del BME680
struct DatosAmbientales {

  //0.0f ayuda a coservar memoria indica un numero float de precion simple lo que ahora calculos inesesarios para esta aplicacion
  float temperatura = 0.0f;
  float humedad = 0.0f;
  float presion = 0.0f;
  float altitud = 0.0f;
  float resistencia_gas = 0.0f;
  float iaq = 0.0f;
  uint8_t precision_iaq = 0;
  uint8_t estado_estabilizacion = 0;
  uint8_t estado_run_in = 0;
  bool iaq_confiable = false;
  bool disponible = false;
  float co2_equivalente = 0;  
  float voc_equivalente = 0;  
  uint8_t precision_co2 = 0;
  uint8_t precision_voc = 0;
};

// Datos de los sensores MQ
struct DatosGases {
  bool mq2 = false;
  int mq7 = 0;
  bool disponible_mq2 = false;
  bool disponible_mq7 = false;
};

extern DatosAmbientales datos_ambientales;
extern DatosGases datos_gases;

#endif