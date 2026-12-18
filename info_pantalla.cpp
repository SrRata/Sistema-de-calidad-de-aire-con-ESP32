// ==========================================
// PARA DISEÑAR LA UI SE USA LOPAKA QUE PERMITE DISEÑAR INTERFACES EN UN ENTORNO AMIGABLE Y EXPORTAR EN CODIGO COMPATIBLE CON LA LIBRERIA ADAFRUIT
// ==========================================

#include "info_pantalla.h"

static const unsigned char PROGMEM image_paint_11_bits[] = {0x04,0x00,0x0a,0x00,0x0a,0x00,0x11,0x00,0x20,0x80,0x40,0x40,0x40,0x40,0x80,0x20,0x80,0x20,0xa0,0x20,0x90,0x20,0x48,0x40,0x20,0x80,0x1f,0x00};

static const unsigned char PROGMEM image_paint_9_bits[] = {0x60,0x90,0x90,0x60};

static const unsigned char PROGMEM image_weather_temperature_bits[] = {0x1c,0x00,0x22,0x00,0x2a,0x00,0x2a,0x00,0x2a,0x00,0x2a,0x00,0x2a,0x00,0x2a,0x00,0x2a,0x00,0x49,0x00,0x9c,0x80,0xae,0x80,0xbe,0x80,0x9c,0x80,0x41,0x00,0x3e,0x00};

void dibujar_info_1(float temperatura, float humedad, int iaq) {
    display.fillScreen(SSD1306_BLACK);
    // string 1
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(3);
    display.setTextWrap(false);
    display.setCursor(4, 19);
    display.print(iaq);
    // string 2
    display.setTextSize(1);
    display.setCursor(20, 5);
    display.print("ICA");
    // line 3
    display.drawLine(58, 5, 58, 58, SSD1306_WHITE);
    // rect 5
    display.fillRoundRect(2, 47, 54, 10, 4, SSD1306_WHITE);
    // string 6
    display.setTextColor(SSD1306_BLACK);
    display.setCursor(7, 48);
    display.print("muy malo");
    // string 7
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(80, 22);
    display.print(temperatura, 0);
    // string 7
    display.setCursor(116, 22);
    display.print("C");
    // paint 9
    display.drawBitmap(113, 18, image_paint_9_bits, 4, 4, SSD1306_WHITE);
    // string 7
    display.setCursor(78, 42);
    display.print(humedad, 0);
    // string 7
    display.setCursor(116, 42);
    display.print("%");
    // paint 11
    display.drawBitmap(66, 43, image_paint_11_bits, 11, 14, SSD1306_WHITE);
    // weather_temperature
    display.drawBitmap(66, 20, image_weather_temperature_bits, 9, 16, SSD1306_WHITE);
    // string 2
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(62, 5);
    display.print("Temp & Hum.");
    display.display();
}




static const unsigned char PROGMEM image_paint_18_bits[] = {0x03,0xfc,0x00,0x03,0xfc,0x00,0x04,0x02,0x00,0x04,0x02,0x00,0x04,0x12,0x00,0x18,0x21,0x80,0x18,0x41,0x80,0x18,0x01,0x80,0x04,0x02,0x00,0x04,0x02,0x00,0x04,0x02,0x00,0x03,0xfc,0x00,0x00,0x60,0x00,0x00,0x60,0x00,0x00,0x60,0x00,0x03,0xfc,0x00,0x03,0xfc,0x00,0xff,0x0f,0xf0,0x03,0xfc,0x00,0x03,0xfc,0x00};
static const unsigned char PROGMEM image_paint_20_bits[] = {0x00,0x00,0x02,0x00,0x00,0x00,0x05,0x00,0x00,0x00,0x05,0x00,0x00,0x00,0x08,0x80,0x00,0x00,0x10,0x40,0x00,0x40,0x10,0x40,0x00,0xa0,0x20,0x20,0x01,0x10,0x40,0x10,0x02,0x09,0x80,0x08,0x04,0x0a,0x00,0x08,0x08,0x04,0x00,0x04,0x30,0x02,0x00,0x02,0xc0,0x01,0x00,0x01};

void dibujar_info_2(float presion, float altura) {
    display.fillScreen(SSD1306_BLACK);
    // string 17
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setTextWrap(false);
    display.setCursor(45, 11);
    display.print(presion, 0);
    // string 18
    display.setTextSize(1);
    display.setCursor(99, 18);
    display.print("mbar");
    // paint 18
    display.drawBitmap(12, 8, image_paint_18_bits, 20, 20, SSD1306_WHITE);
    // string 17
    display.setTextSize(2);
    display.setCursor(45, 41);
    display.print(altura, 0);
    // string 18
    display.setTextSize(1);
    display.setCursor(99, 48);
    display.print("msnm");
    // paint 20
    display.drawBitmap(9, 41, image_paint_20_bits, 32, 13, SSD1306_WHITE);
    display.display();
}


void dibujar_info_3(float eco2, float co) {
    display.fillScreen(SSD1306_BLACK);
    // string 1
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);
    display.setCursor(7, 19);
    display.print("eCO2");
    // string 1
    display.setCursor(19, 44);
    display.print("CO");
    // string 4
    display.setTextSize(2);
    display.setCursor(50, 15);
    display.print(eco2, 0);
    // string 4
    display.setTextSize(1);
    display.setCursor(101, 21);
    display.print("ppm");
    // string 4
    display.setCursor(100, 44);
    display.print("ppm");
    // string 4
    display.setTextSize(2);
    display.setCursor(50, 38);
    display.print(co);
    display.display();
}



void dibujar_info_4(float avoc) {
    display.fillScreen(SSD1306_BLACK);
    // string 1
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);
    display.setCursor(10, 32);
    display.print("aVOC");
    // string 4
    display.setTextSize(2);
    display.setCursor(48, 24);
    display.print("1000");
    // string 4
    display.setTextSize(1);
    display.setCursor(99, 30);
    display.print("ppm");
    display.display();
}


