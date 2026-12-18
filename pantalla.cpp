// #include <pantalla.h>

// void actualizar_pantalla() {
//   switch (actividad_actual) {
    
//     case EMERGENCIA_GAS:
//       // Rutina: Ojos de alarma / alerta roja parpadeante + texto PELIGRO GAS
//       dibujar_alerta_gas();
//       break;

//     case DORMIDO:
//       // Rutina: Ojos cerrados respirando suavemente o "Zzz"
//       animar_sueno();
//       break;

//     case INFO1:
//       // Rutina: Mostrar datos meteorológicos (Temp, Humedad, Presión, Altitud)
//       mostrar_pantalla_clima();
//       break;

//     case INFO2:
//       // Rutina: Mostrar calidad del aire (IAQ, eCO2, bVOC y nivel de precisión)
//       mostrar_pantalla_calidad_aire();
//       break;

//     case DESPIERTO:
//       // Aquí decide qué animación de cara/ojos mostrar según el ambiente
//       switch (ambiente_actual) {
//         case AIRE_VICIADO:
//           animar_ojos_mareados(); // Tos / aire cargado
//           break;
//         case CALOR:
//           animar_ojos_calor();    // Sudando / acalorado
//           break;
//         case FRIO:
//           animar_ojos_frio();     // Temblando / congelado
//           break;
//         case HUMEDO:
//           animar_ojos_humedo();   // Gota / humedad alta
//           break;
//         case NORMAL:
//         default:
//           animar_ojos_felices();  // Parpadeo normal y expresiones amigables
//           break;
//       }
//       break;
//   }
// }
