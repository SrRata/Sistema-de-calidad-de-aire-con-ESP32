// ==========================================
// TODO ESTE CODIGO ES DE AUTORIA DE ... EN YOUTUBE, ES ADAPTADO PARA EL ESP32 EL ORIGINAL TRABAJA CON ARDUINO
// ==========================================

#include "Eyes.h"
#include "config.h"

// ==========================================
// VARIABLES PARA CALCULO DE DIMENSIONES DE OJOS
// ==========================================

int alto_ojo = 40;
int ancho_ojo = 40;
int espacio_entre_ojos = 10;
int redondeo_ojo = 10;

// ==========================================
// OJO IZQUIERDO
// ==========================================

int alto_ojo_izquierdo = alto_ojo;
int ancho_ojo_izquierdo = ancho_ojo;
int ojo_izquierdo_x = 32;
int ojo_izquierdo_y = 32;

// ==========================================
// OJO DERECHO
// ==========================================

int alto_ojo_derecho = alto_ojo;
int ancho_ojo_derecho = ancho_ojo;
int ojo_derecho_x = 32 + ancho_ojo + espacio_entre_ojos;
int ojo_derecho_y = 32;

// ==========================================
// FUNCION DE DIBUJO
// ==========================================

void dibujar_ojos(bool update) {
  display.clearDisplay();

  // Ojo izquierdo.
  int x = int(ojo_izquierdo_x - ancho_ojo_izquierdo / 2);
  int y = int(ojo_izquierdo_y - alto_ojo_izquierdo / 2);

  //display.fillRoundRect(posicion en x, posicion en y, ancho, alto, redondeo de esquinas, color de dibujo (internamente solo indica en el caso de SDD1306_WHITE dibujar prendiendo pixel))

  display.fillRoundRect(
    x, y,
    ancho_ojo_izquierdo,
    alto_ojo_izquierdo,
    redondeo_ojo,
    SSD1306_WHITE);

  // Ojo derecho.
  x = int(ojo_derecho_x - ancho_ojo_derecho / 2);
  y = int(ojo_derecho_y - alto_ojo_derecho / 2);

  display.fillRoundRect(
    x, y,
    ancho_ojo_derecho,
    alto_ojo_derecho,
    redondeo_ojo,
    SSD1306_WHITE);

  //Si update true se actualiza la pantalla, caso contrario las variables cambiar sus valores pero no se dibuja en pantalla

  if (update) {
    display.display();
  }
}

// ==========================================
// FUNCION PARA REGRESAR OJOS A POSICION INICIAL Y VOLVER AL CENTRO
// ==========================================

void ojos_centro(bool update) {
  alto_ojo_izquierdo = alto_ojo;
  ancho_ojo_izquierdo = ancho_ojo;

  alto_ojo_derecho = alto_ojo;
  ancho_ojo_derecho = ancho_ojo;

  ojo_izquierdo_x =
    OLED_ANCHO / 2 - ancho_ojo / 2 - espacio_entre_ojos / 2;

  ojo_izquierdo_y = OLED_ALTO / 2;

  ojo_derecho_x =
    OLED_ANCHO / 2 + ancho_ojo / 2 + espacio_entre_ojos / 2;

  ojo_derecho_y = OLED_ALTO / 2;

  dibujar_ojos(update);
}

// ==========================================
// FUNCION PARA EL PARPADEO DE OJOS
// ==========================================

void ojos_parpadeo(int velocidad) {
  int altura_original_izq = alto_ojo_izquierdo;
  int altura_original_der = alto_ojo_derecho;

  dibujar_ojos();

  for (int i = 0; i < 3; i++) {
    alto_ojo_izquierdo -= velocidad;
    alto_ojo_derecho -= velocidad;

    if (alto_ojo_izquierdo < 2)
      alto_ojo_izquierdo = 2;

    if (alto_ojo_derecho < 2)
      alto_ojo_derecho = 2;

    dibujar_ojos();
    // delay(1);
  }

  for (int i = 0; i < 3; i++) {
    alto_ojo_izquierdo += velocidad;
    alto_ojo_derecho += velocidad;

    if (alto_ojo_izquierdo > altura_original_izq)
      alto_ojo_izquierdo = altura_original_izq;

    if (alto_ojo_derecho > altura_original_der)
      alto_ojo_derecho = altura_original_der;

    dibujar_ojos();
    // delay(1);
  }

  alto_ojo_izquierdo = altura_original_izq;
  alto_ojo_derecho = altura_original_der;

  dibujar_ojos();
}

// ==========================================
// FUNCION PARA EXPRESION DE DORMIR
// ==========================================

void ojos_dormir() {
  alto_ojo_izquierdo = 2;
  alto_ojo_derecho = 2;

  dibujar_ojos();
}


// ==========================================
// FUNCION PARA EXPRESION DE DESPERTAR
// ==========================================


void ojos_despertar() {
  ojos_dormir();

  for (int h = 2; h <= alto_ojo; h += 2) {
    alto_ojo_izquierdo = h;
    alto_ojo_derecho = h;

    dibujar_ojos();
  }
}


// ==========================================
// FUNCION PARA EXPRESION DE FELICIDAD
// ==========================================


void ojos_felices() {
  ojos_centro(false);

  int compensacion = alto_ojo / 2;

  for (int i = 0; i < 10; i++) {
    display.fillTriangle(
      ojo_izquierdo_x - ancho_ojo_izquierdo / 2 - 1,
      ojo_izquierdo_y + compensacion,
      ojo_izquierdo_x + ancho_ojo_izquierdo / 2 + 1,
      ojo_izquierdo_y + 5 + compensacion,
      ojo_izquierdo_x - ancho_ojo_izquierdo / 2 - 1,
      ojo_izquierdo_y + alto_ojo_izquierdo + compensacion,
      SSD1306_BLACK
    );

    display.fillTriangle(
      ojo_derecho_x + ancho_ojo_derecho / 2 + 1,
      ojo_derecho_y + compensacion,
      ojo_derecho_x - ancho_ojo_derecho / 2 - 1,
      ojo_derecho_y + 5 + compensacion,
      ojo_derecho_x + ancho_ojo_derecho / 2 + 1,
      ojo_derecho_y + alto_ojo_derecho + compensacion,
      SSD1306_BLACK
    );

    compensacion -= 2;

    display.display();
    // delay(1);
  }
}


// ==========================================
// FUNCION PARA DIRIGIR LA MIRADA HACIA UN PUNTO
// ==========================================


void ojos_mirar_hacia(int direccion_x, int direccion_y) {
  int direccion_x_amplitud_movimiento = 8;
  int direccion_y_amplitud_movimiento = 6;
  int amplitud_parpadeo = 8;

  for (int i = 0; i < 1; i++) {
    ojo_izquierdo_x += direccion_x_amplitud_movimiento * direccion_x;
    ojo_derecho_x += direccion_x_amplitud_movimiento * direccion_x;

    ojo_izquierdo_y += direccion_y_amplitud_movimiento * direccion_y;
    ojo_derecho_y += direccion_y_amplitud_movimiento * direccion_y;

    alto_ojo_derecho -= amplitud_parpadeo;
    alto_ojo_izquierdo -= amplitud_parpadeo;

    dibujar_ojos();
    // delay(1);
  }

  for (int i = 0; i < 1; i++) {
    ojo_izquierdo_x += direccion_x_amplitud_movimiento * direccion_x;
    ojo_derecho_x += direccion_x_amplitud_movimiento * direccion_x;

    ojo_izquierdo_y += direccion_y_amplitud_movimiento * direccion_y;
    ojo_derecho_y += direccion_y_amplitud_movimiento * direccion_y;

    alto_ojo_derecho += amplitud_parpadeo;
    alto_ojo_izquierdo += amplitud_parpadeo;

    dibujar_ojos();
    // delay(1);
  }
}


// ==========================================
// FUNCION PARA DIRIGIR LA MIRADA HACIA UN PUNTO HACIENDO UN OJO MAS GRANDE
// ==========================================


void mover_ojo_grande(int direccion) {
  int direccion_sobredimension = 1;
  int amplitud_movimiento_direccion = 2;
  int amplitud_parpadeo = 5;

  for (int i = 0; i < 3; i++) {
    ojo_izquierdo_x += amplitud_movimiento_direccion * direccion;
    ojo_derecho_x += amplitud_movimiento_direccion * direccion;

    alto_ojo_derecho -= amplitud_parpadeo;
    alto_ojo_izquierdo -= amplitud_parpadeo;

    if (direccion > 0) {
      alto_ojo_derecho += direccion_sobredimension;
      ancho_ojo_derecho += direccion_sobredimension;
    } else {
      alto_ojo_izquierdo += direccion_sobredimension;
      ancho_ojo_izquierdo += direccion_sobredimension;
    }

    dibujar_ojos();
    // delay(1);
  }

  for (int i = 0; i < 3; i++) {
    ojo_izquierdo_x += amplitud_movimiento_direccion * direccion;
    ojo_derecho_x += amplitud_movimiento_direccion * direccion;

    alto_ojo_derecho += amplitud_parpadeo;
    alto_ojo_izquierdo += amplitud_parpadeo;

    if (direccion > 0) {
      alto_ojo_derecho += direccion_sobredimension;
      ancho_ojo_derecho += direccion_sobredimension;
    } else {
      alto_ojo_izquierdo += direccion_sobredimension;
      ancho_ojo_izquierdo += direccion_sobredimension;
    }

    dibujar_ojos();
    // delay(1);
  }

  delay(800);

  for (int i = 0; i < 3; i++) {
    ojo_izquierdo_x -= amplitud_movimiento_direccion * direccion;
    ojo_derecho_x -= amplitud_movimiento_direccion * direccion;

    alto_ojo_derecho -= amplitud_parpadeo;
    alto_ojo_izquierdo -= amplitud_parpadeo;

    if (direccion > 0) {
      alto_ojo_derecho -= direccion_sobredimension;
      ancho_ojo_derecho -= direccion_sobredimension;
    } else {
      alto_ojo_izquierdo -= direccion_sobredimension;
      ancho_ojo_izquierdo -= direccion_sobredimension;
    }

    dibujar_ojos();
    // delay(1);
  }

  for (int i = 0; i < 3; i++) {
    ojo_izquierdo_x -= amplitud_movimiento_direccion * direccion;
    ojo_derecho_x -= amplitud_movimiento_direccion * direccion;

    alto_ojo_derecho += amplitud_parpadeo;
    alto_ojo_izquierdo += amplitud_parpadeo;

    if (direccion > 0) {
      alto_ojo_derecho -= direccion_sobredimension;
      ancho_ojo_derecho -= direccion_sobredimension;
    } else {
      alto_ojo_izquierdo -= direccion_sobredimension;
      ancho_ojo_izquierdo -= direccion_sobredimension;
    }

    dibujar_ojos();
    // delay(1);
  }

  ojos_centro();
}


//MOVER HACIA LA IZQUIERDA

void mover_ojo_grande_izquierda() {
  mover_ojo_grande(-1);
}

//MOVER HACIA LA DERECHA

void mover_ojo_grande_derecha() {
  mover_ojo_grande(1);
}
