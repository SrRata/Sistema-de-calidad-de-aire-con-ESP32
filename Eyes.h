#ifndef EYES_H
#define EYES_H
#include <Adafruit_SSD1306.h>
#include <Arduino.h> 

// Le avisa al .cpp que 'display' ya existe en el archivo principal
extern Adafruit_SSD1306 display;

// ==========================================
// DECLARACION DE VARIABLES PARA CALCULO DE DIMENSIONES Y POSICIONES DE OJOS
// ==========================================

extern int alto_ojo;
extern int ancho_ojo;
extern int espacio_entre_ojos;
extern int redondeo_ojo;

extern int alto_ojo_izquierdo;
extern int ancho_ojo_izquierdo;
extern int ojo_izquierdo_x;
extern int ojo_izquierdo_y;

extern int alto_ojo_derecho;
extern int ancho_ojo_derecho;
extern int ojo_derecho_x;
extern int ojo_derecho_y;

void dibujar_ojos(bool update = true);
void ojos_centro(bool update = true);
void ojos_parpadeo(int velocidad = 12); //velocida de parpadeo por defecto
void ojos_dormir();
void ojos_despertar();
void ojos_felices();
void ojos_mirar_hacia(int direccion_x, int direccion_y);
void mover_ojo_grande(int direccion);
void mover_ojo_grande_izquierda();
void mover_ojo_grande_derecha();

#endif
