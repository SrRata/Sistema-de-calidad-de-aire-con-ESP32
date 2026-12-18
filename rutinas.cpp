// #include "Eyes.h"

// //como esta se ejecuta en el setup conservamos el delay

// void rutina_iniciar_sistema() {
//   ojos_centro(false);
//   ojos_dormir();
//   delay(800);
//   ojos_despertar();
//   delay(250);
//   ojos_parpadeo(12);
//   delay(300);
//   mover_ojo_grande_derecha();
//   delay(300);
//   mover_ojo_grande_izquierda();
//   delay(300);
//   ojos_felices();
//   delay(1200);
//   ojos_centro();
// }

// unsigned long tiempo_tranquilo = 0;
// int estado_ojos = 0;
// int accion_tranquila = -1;

// void rutina_tranquilo() {
//   if (estado_ojos == 0) {
//     if (millis() - tiempo_tranquilo >= 2000) {
//       accion_tranquila = random(0, 5);
//       estado_ojos = 1;
//     }
//     return;
//   }
//   switch (accion_tranquila) {
//     case 0:
//     case 1:
//       ojos_parpadeo(12);
//       tiempo_tranquilo = millis();
//       estado_ojos = 0;
//       break;
//     case 2:
//       if (estado_ojos == 1) {
//         ojos_parpadeo(12);
//         tiempo_tranquilo = millis();
//         estado_ojos = 2;
//       }
//       else if (millis() - tiempo_tranquilo >= 120) {
//         ojos_parpadeo(12);
//         tiempo_tranquilo = millis();
//         estado_ojos = 0;
//       }
//       break;
//     case 3:
//       if (estado_ojos == 1) {
//         ojos_mirar_hacia(-1, 0);
//         tiempo_tranquilo = millis();
//         estado_ojos = 2;
//       }
//       else if (millis() - tiempo_tranquilo >= 900) {
//         ojos_centro();
//         tiempo_tranquilo = millis();
//         estado_ojos = 0;
//       }
//       break;
//     case 4:
//       if (estado_ojos == 1) {
//         ojos_mirar_hacia(1, 0);
//         tiempo_tranquilo = millis();
//         estado_ojos = 2;
//       }
//       else if (millis() - tiempo_tranquilo >= 900) {
//         ojos_centro();
//         tiempo_tranquilo = millis();
//         estado_ojos = 0;
//       }
//       break;
//   }
// }


// void rutina_sueno_progresivo() {
//   int altura_actual = alto_ojo_izquierdo;
//   int mitad = altura_actual / 2;

//   if (mitad < 6)
//     mitad = 6;

//   for (int h = altura_actual; h >= mitad; h -= 2) {
//     alto_ojo_izquierdo = h;
//     alto_ojo_derecho = h;

//     dibujar_ojos();
//     delay(30);
//   }

//   delay(600);

//   for (int h = mitad; h <= altura_actual - 4; h += 2) {
//     alto_ojo_izquierdo = h;
//     alto_ojo_derecho = h;

//     dibujar_ojos();
//     delay(30);
//   }

//   delay(400);

//   for (int h = alto_ojo_izquierdo; h >= 2; h -= 2) {
//     alto_ojo_izquierdo = h;
//     alto_ojo_derecho = h;

//     dibujar_ojos();
//     delay(40);
//   }
// }


// void rutina_despertar_golpeteo() {
//   ojos_centro(false);

//   alto_ojo_izquierdo = 48;
//   ancho_ojo_izquierdo = 46;

//   alto_ojo_derecho = 48;
//   ancho_ojo_derecho = 46;

//   dibujar_ojos();
//   delay(350);

//   ojos_centro();
//   ojos_parpadeo(12);
//   delay(150);

//   ojos_mirar_hacia(-1, 0);
//   delay(350);

//   ojos_centro();
//   ojos_mirar_hacia(1, 0);
//   delay(350);

//   ojos_centro();
//   ojos_felices();
//   delay(1200);

//   ojos_centro();
// }


// void rutina_mareo_golpes() {
//   ojos_centro();

//   for (int i = 0; i < 3; i++) {
//     ojos_mirar_hacia(-1, 0);
//     delay(120);

//     ojos_centro();
//     ojos_mirar_hacia(1, 0);
//     delay(120);

//     ojos_centro();
//   }

//   ojo_izquierdo_x += 6;
//   ojo_derecho_x -= 6;

//   alto_ojo_izquierdo = 28;
//   alto_ojo_derecho = 34;

//   dibujar_ojos();
//   delay(900);

//   ojos_parpadeo(12);
//   ojos_centro();
// }


// void modo_calor_activo() {
//   ojos_centro(false);

//   for (int paso = 0; paso < 10; paso++) {
//     alto_ojo_izquierdo -= 2;
//     alto_ojo_derecho -= 2;

//     ojo_izquierdo_y += 1;
//     ojo_derecho_y += 1;

//     dibujar_ojos();
//     delay(35);
//   }
// }


// void modo_frio_activo() {
//   ojos_centro(false);

//   alto_ojo_izquierdo = 30;
//   ancho_ojo_izquierdo = 34;

//   alto_ojo_derecho = 30;
//   ancho_ojo_derecho = 34;

//   dibujar_ojos();
// }


// void rutina_tiritar_corto() {
//   for (int t = 0; t < 12; t++) {
//     int vibracion = (t % 2 == 0) ? 2 : -2;

//     ojo_izquierdo_x += vibracion;
//     ojo_derecho_x += vibracion;

//     dibujar_ojos();
//     delay(30);

//     ojo_izquierdo_x -= vibracion;
//     ojo_derecho_x -= vibracion;
//   }

//   dibujar_ojos();
// }


// void rutina_aire_viciado() {
//   ojos_centro();

//   alto_ojo_izquierdo = 12;
//   alto_ojo_derecho = 12;

//   dibujar_ojos();
//   delay(350);

//   for (int i = 0; i < 4; i++) {
//     alto_ojo_izquierdo = 2;
//     alto_ojo_derecho = 2;

//     dibujar_ojos();
//     delay(80);

//     alto_ojo_izquierdo = 14;
//     alto_ojo_derecho = 14;

//     dibujar_ojos();
//     delay(120);
//   }

//   delay(500);
//   ojos_centro();
// }


// void rutina_alerta_gas() {
//   for (int i = 0; i < 4; i++) {
//     ojos_centro(false);

//     alto_ojo_izquierdo = 50;
//     ancho_ojo_izquierdo = 46;

//     alto_ojo_derecho = 50;
//     ancho_ojo_derecho = 46;

//     dibujar_ojos();
//     delay(250);

//     display.clearDisplay();
//     display.display();

//     delay(150);
//   }

//   ojos_centro();
// }







#include "Eyes.h"

// =====================================================
// VARIABLES GENERALES
// =====================================================

unsigned long tiempo_tranquilo = 0;
unsigned long tiempo_animacion = 0;

int estado_ojos = 0;
int accion_tranquila = -1;

bool rutina_activa = false;

// Variables auxiliares para animaciones
int paso_animacion = 0;
int contador_animacion = 0;
int altura_inicial = 0;
int altura_mitad = 0;


// =====================================================
// INICIAR SISTEMA
// =====================================================

// Esta rutina se ejecuta una sola vez en setup.
// Se conserva delay deliberadamente, como en tu código.

void rutina_iniciar_sistema() {

  ojos_centro(false);
  ojos_dormir();
  delay(800);

  ojos_despertar();
  delay(250);

  ojos_parpadeo(12);
  delay(300);

  mover_ojo_grande_derecha();
  delay(300);

  mover_ojo_grande_izquierda();
  delay(300);

  ojos_felices();
  delay(1200);

  ojos_centro();
}


// =====================================================
// RUTINA TRANQUILO
// =====================================================

void rutina_tranquilo() {

  unsigned long ahora = millis();

  if (estado_ojos == 0) {

    if (ahora - tiempo_tranquilo >= 2000) {

      accion_tranquila = random(0, 5);
      estado_ojos = 1;
      tiempo_tranquilo = ahora;
    }

    return;
  }

  switch (accion_tranquila) {

    case 0:
    case 1:

      ojos_parpadeo(12);

      tiempo_tranquilo = ahora;
      estado_ojos = 0;

      break;


    case 2:

      if (estado_ojos == 1) {

        ojos_parpadeo(12);

        tiempo_tranquilo = ahora;
        estado_ojos = 2;
      }

      else if (ahora - tiempo_tranquilo >= 120) {

        ojos_parpadeo(12);

        tiempo_tranquilo = ahora;
        estado_ojos = 0;
      }

      break;


    case 3:

      if (estado_ojos == 1) {

        ojos_mirar_hacia(-1, 0);

        tiempo_tranquilo = ahora;
        estado_ojos = 2;
      }

      else if (ahora - tiempo_tranquilo >= 900) {

        ojos_centro();

        tiempo_tranquilo = ahora;
        estado_ojos = 0;
      }

      break;


    case 4:

      if (estado_ojos == 1) {

        ojos_mirar_hacia(1, 0);

        tiempo_tranquilo = ahora;
        estado_ojos = 2;
      }

      else if (ahora - tiempo_tranquilo >= 900) {

        ojos_centro();

        tiempo_tranquilo = ahora;
        estado_ojos = 0;
      }

      break;
  }
}


// =====================================================
// SUEÑO PROGRESIVO
// =====================================================

void rutina_sueno_progresivo() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;

    altura_inicial = alto_ojo_izquierdo;
    altura_mitad = altura_inicial / 2;

    if (altura_mitad < 6)
      altura_mitad = 6;

    tiempo_animacion = ahora;
  }

  if (ahora - tiempo_animacion < 30 &&
      paso_animacion < 2) return;

  switch (paso_animacion) {

    case 0:

      alto_ojo_izquierdo -= 2;
      alto_ojo_derecho -= 2;

      if (alto_ojo_izquierdo <= altura_mitad) {

        alto_ojo_izquierdo = altura_mitad;
        alto_ojo_derecho = altura_mitad;

        paso_animacion = 1;
        tiempo_animacion = ahora;
      }

      dibujar_ojos();

      break;


    case 1:

      if (ahora - tiempo_animacion >= 600) {

        paso_animacion = 2;
        tiempo_animacion = ahora;
      }

      break;


    case 2:

      alto_ojo_izquierdo += 2;
      alto_ojo_derecho += 2;

      if (alto_ojo_izquierdo >= altura_inicial - 4) {

        alto_ojo_izquierdo = altura_inicial - 4;
        alto_ojo_derecho = altura_inicial - 4;

        paso_animacion = 3;
        tiempo_animacion = ahora;
      }

      dibujar_ojos();

      break;


    case 3:

      if (ahora - tiempo_animacion >= 400) {

        paso_animacion = 4;
        tiempo_animacion = ahora;
      }

      break;


    case 4:

      alto_ojo_izquierdo -= 2;
      alto_ojo_derecho -= 2;

      if (alto_ojo_izquierdo <= 2) {

        alto_ojo_izquierdo = 2;
        alto_ojo_derecho = 2;

        dibujar_ojos();

        rutina_activa = false;
        return;
      }

      dibujar_ojos();

      break;
  }

  tiempo_animacion = ahora;
}


// =====================================================
// DESPERTAR POR GOLPETEO
// =====================================================

void rutina_despertar_golpeteo() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;
    tiempo_animacion = ahora;

    ojos_centro(false);
  }

  if (ahora - tiempo_animacion < 350) return;

  switch (paso_animacion) {

    case 0:

      alto_ojo_izquierdo = 48;
      ancho_ojo_izquierdo = 46;

      alto_ojo_derecho = 48;
      ancho_ojo_derecho = 46;

      dibujar_ojos();

      paso_animacion = 1;
      tiempo_animacion = ahora;

      break;


    case 1:

      ojos_centro();
      ojos_parpadeo(12);

      paso_animacion = 2;
      tiempo_animacion = ahora;

      break;


    case 2:

      ojos_mirar_hacia(-1, 0);

      paso_animacion = 3;
      tiempo_animacion = ahora;

      break;


    case 3:

      ojos_centro();
      ojos_mirar_hacia(1, 0);

      paso_animacion = 4;
      tiempo_animacion = ahora;

      break;


    case 4:

      ojos_centro();
      ojos_felices();

      paso_animacion = 5;
      tiempo_animacion = ahora;

      break;


    case 5:

      if (ahora - tiempo_animacion >= 1200) {

        ojos_centro();

        rutina_activa = false;
      }

      break;
  }
}


// =====================================================
// MAREO POR GOLPES
// =====================================================

void rutina_mareo_golpes() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;
    contador_animacion = 0;

    ojos_centro();
    tiempo_animacion = ahora;
  }

  if (ahora - tiempo_animacion < 120) return;

  switch (paso_animacion) {

    case 0:

      ojos_mirar_hacia(-1, 0);

      paso_animacion = 1;
      break;


    case 1:

      ojos_centro();
      ojos_mirar_hacia(1, 0);

      paso_animacion = 2;
      break;


    case 2:

      ojos_centro();

      contador_animacion++;

      if (contador_animacion >= 3) {

        paso_animacion = 3;
      }
      else {

        paso_animacion = 0;
      }

      break;


    case 3:

      ojo_izquierdo_x += 6;
      ojo_derecho_x -= 6;

      alto_ojo_izquierdo = 28;
      alto_ojo_derecho = 34;

      dibujar_ojos();

      paso_animacion = 4;
      tiempo_animacion = ahora;

      break;


    case 4:

      if (ahora - tiempo_animacion >= 900) {

        ojos_parpadeo(12);
        ojos_centro();

        rutina_activa = false;
      }

      break;
  }

  tiempo_animacion = ahora;
}


// =====================================================
// MODO CALOR
// =====================================================

void modo_calor_activo() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;
    tiempo_animacion = ahora;

    ojos_centro(false);
  }

  if (ahora - tiempo_animacion < 35) return;

  if (paso_animacion < 10) {

    alto_ojo_izquierdo -= 2;
    alto_ojo_derecho -= 2;

    ojo_izquierdo_y++;
    ojo_derecho_y++;

    dibujar_ojos();

    paso_animacion++;

    tiempo_animacion = ahora;
  }

  else {

    rutina_activa = false;
  }
}


// =====================================================
// MODO FRÍO
// =====================================================

void modo_frio_activo() {

  ojos_centro(false);

  alto_ojo_izquierdo = 30;
  ancho_ojo_izquierdo = 34;

  alto_ojo_derecho = 30;
  ancho_ojo_derecho = 34;

  dibujar_ojos();
}


// =====================================================
// TIRITAR
// =====================================================

void rutina_tiritar_corto() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;
    tiempo_animacion = ahora;
  }

  if (ahora - tiempo_animacion < 30) return;

  if (paso_animacion < 12) {

    int vibracion = (paso_animacion % 2 == 0) ? 2 : -2;

    ojo_izquierdo_x += vibracion;
    ojo_derecho_x += vibracion;

    dibujar_ojos();

    // Regresar al punto original en el siguiente paso
    paso_animacion++;

    tiempo_animacion = ahora;
  }

  else {

    dibujar_ojos();

    rutina_activa = false;
  }
}


// =====================================================
// AIRE VICIADO
// =====================================================

void rutina_aire_viciado() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;

    ojos_centro();

    alto_ojo_izquierdo = 12;
    alto_ojo_derecho = 12;

    dibujar_ojos();

    tiempo_animacion = ahora;

    return;
  }

  switch (paso_animacion) {

    case 0:

      if (ahora - tiempo_animacion >= 350) {

        paso_animacion = 1;
        contador_animacion = 0;
        tiempo_animacion = ahora;
      }

      break;


    case 1:

      alto_ojo_izquierdo = 2;
      alto_ojo_derecho = 2;

      dibujar_ojos();

      paso_animacion = 2;
      tiempo_animacion = ahora;

      break;


    case 2:

      if (ahora - tiempo_animacion >= 80) {

        alto_ojo_izquierdo = 14;
        alto_ojo_derecho = 14;

        dibujar_ojos();

        paso_animacion = 3;
        tiempo_animacion = ahora;
      }

      break;


    case 3:

      if (ahora - tiempo_animacion >= 120) {

        contador_animacion++;

        if (contador_animacion >= 4) {

          paso_animacion = 4;
        }
        else {

          paso_animacion = 1;
        }

        tiempo_animacion = ahora;
      }

      break;


    case 4:

      if (ahora - tiempo_animacion >= 500) {

        ojos_centro();

        rutina_activa = false;
      }

      break;
  }
}


// =====================================================
// ALERTA DE GAS
// =====================================================

void rutina_alerta_gas() {

  unsigned long ahora = millis();

  if (!rutina_activa) {

    rutina_activa = true;
    paso_animacion = 0;
    contador_animacion = 0;

    tiempo_animacion = ahora;
  }

  if (ahora - tiempo_animacion <
      ((paso_animacion % 2 == 0) ? 250 : 150)) return;

  switch (paso_animacion) {

    case 0:
    case 2:
    case 4:
    case 6:

      ojos_centro(false);

      alto_ojo_izquierdo = 50;
      ancho_ojo_izquierdo = 46;

      alto_ojo_derecho = 50;
      ancho_ojo_derecho = 46;

      dibujar_ojos();

      break;


    case 1:
    case 3:
    case 5:
    case 7:

      display.clearDisplay();
      display.display();

      break;
  }

  paso_animacion++;
  tiempo_animacion = ahora;

  if (paso_animacion >= 8) {

    ojos_centro();

    rutina_activa = false;
  }
}

