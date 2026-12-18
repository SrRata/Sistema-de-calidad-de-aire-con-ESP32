// #include "estados.h"
// #include "datos_sensores.h"

// actividad_actual = DESPIERTO;
// ambiente_actual = NORMAL;
// ambiente_anterior = NORMAL;

// // Temporizadores para controlar el sueño y pantallas
// unsigned long ultima_interaccion = 0;
// constexpr unsigned long TIEMPO_PARA_DORMIR = 60000UL;      // 30 segundos sin taps para dormirse
// constexpr unsigned long TIEMPO_SALIR_INFO = 15000UL;       // Opcional: vuelve a DESPIERTO si dejan INFO abierto 15s

// void actualizar_estados(bool tap_detectado) {
//   unsigned long ahora = millis();

//   // =========================================================
//   // 1. PRIORIDAD MÁXIMA: EMERGENCIA POR GAS (Interrumpe todo)
//   // =========================================================
//   if (peligro_gas) {
//     if (actividad_actual != EMERGENCIA_GAS) {
//       actividad_actual = EMERGENCIA_GAS;
//       emergencia_pendiente = true;
//     }
//     return; // No procesa taps ni sueño mientras haya peligro
//   } else if (actividad_actual == EMERGENCIA_GAS) {
//     actividad_actual = DESPIERTO;
//     ultima_interaccion = ahora;
//     reaccion_ambiental_pendiente = true;
//   }

//   // =========================================================
//   // 2. GESTIÓN DE TAPS Y TIEMPOS DE ACTIVIDAD (Pantalla/Modos)
//   // =========================================================
//   if (tap_detectado) {
//     ultima_interaccion = ahora; // Reinicia el reloj de sueño cada vez que hay un toque

//     switch (actividad_actual) {
//       case DORMIDO:
//         actividad_actual = DESPIERTO; // Primer tap despierta al robot
//         reaccion_ambiental_pendiente = true;
//         break;

//       case DESPIERTO:
//         actividad_actual = INFO1;     // Tap estando despierto -> Pantalla Info 1
//         break;

//       case INFO1:
//         actividad_actual = INFO2;     // Segundo tap -> Pantalla Info 2
//         break;

//       case INFO2:
//         actividad_actual = DESPIERTO; // Tercer tap -> Regresa a animaciones/clima
//         reaccion_ambiental_pendiente = true;
//         break;

//       default:
//         break;
//     }
//   } else {
//     // Si NO hubo tap, revisamos los temporizadores automáticos:
//     if (actividad_actual == DESPIERTO && (ahora - ultima_interaccion >= TIEMPO_PARA_DORMIR)) {
//       actividad_actual = DORMIDO; // Se duerme por inactividad
//     } 
//     // (Opcional) Si se queda en INFO1 o INFO2 sin tocar nada, vuelve a animaciones antes de dormirse
//     else if ((actividad_actual == INFO1 || actividad_actual == INFO2) && (ahora - ultima_interaccion >= TIEMPO_SALIR_INFO)) {
//       actividad_actual = DESPIERTO;
//       ultima_interaccion = ahora; // Le da otros 30s despierto antes de dormirse
//     }
//   }

//   // =========================================================
//   // 3. EVALUACIÓN AMBIENTAL (Sensores BME680)
//   // =========================================================
//   if (!datos_ambientales.disponible) {
//     return;
//   }

//   if (datos_ambientales.iaq_confiable &&
//       ((ambiente_actual != AIRE_VICIADO && datos_ambientales.iaq >= 101.0f) ||
//        (ambiente_actual == AIRE_VICIADO && datos_ambientales.iaq > 90.0f))) {
//     ambiente_actual = AIRE_VICIADO;
//   } else if ((ambiente_actual != CALOR && datos_ambientales.temperatura >= 28.5f) ||
//              (ambiente_actual == CALOR && datos_ambientales.temperatura > 27.5f)) {
//     ambiente_actual = CALOR;
//   } else if ((ambiente_actual != FRIO && datos_ambientales.temperatura <= 15.5f) ||
//              (ambiente_actual == FRIO && datos_ambientales.temperatura < 16.5f)) {
//     ambiente_actual = FRIO;
//   } else if ((ambiente_actual != HUMEDO && datos_ambientales.humedad >= 78.0f) ||
//              (ambiente_actual == HUMEDO && datos_ambientales.humedad > 74.0f)) {
//     ambiente_actual = HUMEDO;
//   } else {
//     ambiente_actual = NORMAL;
//   }

//   if (ambiente_actual != ambiente_anterior) {
//     ambiente_anterior = ambiente_actual;
//     reaccion_ambiental_pendiente = true;
//   }
// }
