#ifndef CONFIG_H
#define CONFIG_H

// Comunicación I2C
#define I2C_SDA 21
#define I2C_SCL 22

// Buzzer
#define PIN_BUZZER 25

// Pantalla OLED
#define OLED_ANCHO 128
#define OLED_ALTO 64
#define OLED_RESET -1
#define OLED_OJOS_DIRECCION 0x3C

// Sensores I2C
#define BME680_DIRECCION_1 0x76
#define BME680_DIRECCION_2 0x77
#define MPU6050_DIRECCION 0x68
#define MPU_PIN_INT 19

// Sensor MQ-2
#define MQ2_PIN 18

// LED de alerta
#define PIN_LED_ALERTA 2

// Temporizadores
constexpr unsigned long TIEMPO_INACTIVIDAD_DORMIR = 60000;
constexpr unsigned long TIEMPO_CALENTAMIENTO_MQ7 = 60000;

constexpr unsigned long INTERVALO_LECTURA_MQ2 = 100;
constexpr unsigned long TIEMPO_CONFIRMACION_MQ2 = 2000;

#endif
