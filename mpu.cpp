//este codigo busca configuar el mpu para que al detectar cambios bruscos, en este caso golpes (taps) envie medinte su salida digital int un pulo al gpio19 para saber cuando hay un golpe. Leemos la lectura, con prioridad sobre todo el resto del codigo

#include "mpu.h"
#include "config.h"
#include "wifi.h"
#include "control_wifi.h"


volatile bool golpe_detectado = false;
volatile unsigned long tiempo_ultimo_golpe = 0;

void IRAM_ATTR al_detectar_golpe() {
  //con ahora y tiempo de ultimo golpe se hace un filttro anti rebotes, evitando que el sensor lea como dos golpes o mas cuando se da uno
  unsigned long ahora = millis();
  if (ahora - tiempo_ultimo_golpe > 300) {
    golpe_detectado = true;
    tiempo_ultimo_golpe = ahora;
    debug_wifi("mpu: golpe detectado");  //Debug
  }
}

void iniciar_mpu() {
  // Despertar MPU6050

  //Abre canal de comunicacion mediante i2c al sensor para configurar
  Wire.beginTransmission(MPU6050_DIRECCION);
  // Escribe un 0 para sacar al sensor del modo de reposo y encenderlo
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
  Wire.beginTransmission(MPU6050_DIRECCION);
  //Configura el filtro paso alto del acelerómetro (0x01) para ignorar la gravedad constante y medir solo cambios bruscos
  Wire.write(0x1C);
  Wire.write(0x01);
  Wire.endTransmission();
  Wire.beginTransmission(MPU6050_DIRECCION);
  //Define el umbral de fuerza o sensibilidad en 25. Si el golpe supera esa fuerza, se activa la alerta
  Wire.write(0x1F);
  Wire.write(25);
  Wire.endTransmission();
  Wire.beginTransmission(MPU6050_DIRECCION);
  //Establece que el movimiento brusco debe durar al menos 2 milisegundos para considerarse un golpe válido.
  Wire.write(0x20);
  Wire.write(2);
  Wire.endTransmission();
  Wire.beginTransmission(MPU6050_DIRECCION);
  //Activa la interrupción por detección de movimiento (0x40) para que el sensor envíe un pulso eléctrico por su pin INT
  Wire.write(0x38);
  Wire.write(0x40);
  Wire.endTransmission();

  pinMode(MPU_PIN_INT, INPUT);
  //Conecta el pin 19 a la función al_detectar_golpe, activándola cada vez que la señal sube de voltaje (RISING)
  attachInterrupt(digitalPinToInterrupt(MPU_PIN_INT), al_detectar_golpe, RISING);
}

bool hubo_golpe() {
  // Limpiar aviso interno del MPU si el pin INT subió
  if (digitalRead(MPU_PIN_INT) == HIGH) {
    //Cuando el sensor detecta un golpe, deja su pin de alerta encendido hasta que alguien lea su registro de estado. El código lee este registro para apagar la alerta y dejar al sensor listo para el próximo impacto
    Wire.beginTransmission(MPU6050_DIRECCION);
    Wire.write(0x3A);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_DIRECCION, 1, true);
    Wire.read();
  }

  if (golpe_detectado) {
    golpe_detectado = false;
    return true;
  }

  return false;
}
