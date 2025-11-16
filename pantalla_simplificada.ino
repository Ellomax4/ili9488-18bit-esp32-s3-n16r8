#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>

#include "Arduino_GFX_dev_device.h"
#include "Arduino_GFX_pins.h"
#include "Arduino_GFX_databus.h"
#include "Arduino_GFX_display.h"

// Pines TFT y Touch
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TFT_MOSI 11
#define TFT_SCLK 12
#define TFT_MISO 13  // si se usa
#define GFX_BL    7

#define TOUCH_CS   4
#define TOUCH_IRQ  36

SPIClass mySPI(SPI);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

int32_t w, h;
bool calibrated = false;
uint16_t calXmin, calXmax, calYmin, calYmax;
Preferences prefs;

// --- Lectura estable del touch ---
TS_Point getStablePoint() {
  TS_Point points[5];
  for(int i=0;i<5;i++){ points[i]=ts.getPoint(); delayMicroseconds(100); }
  int x_min = points[0].x, x_max = points[0].x;
  int y_min = points[0].y, y_max = points[0].y;
  long x_sum=0, y_sum=0;
  for(int i=0;i<5;i++){
    if(points[i].x<x_min) x_min=points[i].x;
    if(points[i].x>x_max) x_max=points[i].x;
    if(points[i].y<y_min) y_min=points[i].y;
    if(points[i].y>y_max) y_max=points[i].y;
    x_sum += points[i].x; y_sum += points[i].y;
  }
  x_sum -= (x_min + x_max);
  y_sum -= (y_min + y_max);
  return TS_Point(x_sum/3, y_sum/3, 1);
}

// --- Setup ---
void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando pantalla + tactil (ESP32-S3)");

  if(!gfx->begin()){
    Serial.println("gfx->begin() failed!");
    while(true);
  }

  w = gfx->width();
  h = gfx->height();

  mySPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI);
  ts.begin(mySPI);
  ts.setRotation(2); // Rotación ajustable
  mySPI.setFrequency(12000000);

#ifdef GFX_BL
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);
#endif

  // Cargar calibración guardada
  prefs.begin("touch", false);
  calXmin = prefs.getUShort("calXmin", 0);
  calXmax = prefs.getUShort("calXmax", w-1);
  calYmin = prefs.getUShort("calYmin", 0);
  calYmax = prefs.getUShort("calYmax", h-1);

  calibrated = true; // Usamos calibración guardada si existe

  // Mostrar Hola Mundo
  gfx->fillScreen(BLACK);
  gfx->setTextSize(3);
  gfx->setTextColor(WHITE);
  gfx->setCursor(w/4, h/2);
  gfx->println("Hola Mundo");
}

// --- Loop ---
void loop() {
  if(!calibrated) return;

  if(ts.touched()){
    TS_Point p = getStablePoint();
    int x = map(p.x, calXmin, calXmax, 0, w);
    int y = map(p.y, calYmin, calYmax, 0, h);
    x = constrain(x, 0, w-1);
    y = constrain(y, 0, h-1);

    Serial.print("Touch en X: "); Serial.print(x);
    Serial.print(" Y: "); Serial.println(y);
  }

  delay(10);
}
