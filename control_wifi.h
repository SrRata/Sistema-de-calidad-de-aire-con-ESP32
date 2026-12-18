
#ifndef WIFI_AIRBOT_H
#define WIFI_AIRBOT_H
#include <Arduino.h>

void inicializar_wifi();
void procesar_wifi();
bool wifi_conectado();

void inicializar_debug();
void procesar_debug();
void debug_wifi(const String &mensaje);

#endif
