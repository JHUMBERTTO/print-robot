#include "ColorSensor.h"

// --- Constructor ---
ColorSensor::ColorSensor(Pins p, Scale s) : pins_(p), scale_(s) {}

// --- Inicialización ---
void ColorSensor::begin() {
  pinMode(pins_.s0, OUTPUT); pinMode(pins_.s1, OUTPUT);
  pinMode(pins_.s2, OUTPUT); pinMode(pins_.s3, OUTPUT);
  pinMode(pins_.out, INPUT);
  setScale(scale_);
}

void ColorSensor::setScale(Scale s) {
  scale_ = s;
  if      (s == S2)  { digitalWrite(pins_.s0, LOW);  digitalWrite(pins_.s1, HIGH); }
  else if (s == S20) { digitalWrite(pins_.s0, HIGH); digitalWrite(pins_.s1, LOW);  }
  else               { digitalWrite(pins_.s0, HIGH); digitalWrite(pins_.s1, HIGH); }
}

// --- Selección de filtro de color ---
void ColorSensor::setFilter(char c) {
  switch (toupper(c)) {
    case 'R': digitalWrite(pins_.s2, LOW);  digitalWrite(pins_.s3, LOW);  break;
    case 'G': digitalWrite(pins_.s2, HIGH); digitalWrite(pins_.s3, HIGH); break;
    case 'B': digitalWrite(pins_.s2, LOW);  digitalWrite(pins_.s3, HIGH); break;
    default:  digitalWrite(pins_.s2, HIGH); digitalWrite(pins_.s3, LOW);  break; // Clear
  }
}

// --- Lectura de frecuencia ---
uint32_t ColorSensor::readHz(char c) {
  setFilter(c);
  delay(300); // Delay, de la lectura para mas control
  const unsigned long T = 30000UL;
  unsigned long tH = pulseIn(pins_.out, HIGH, T);
  unsigned long tL = pulseIn(pins_.out, LOW,  T);
  if (!tH || !tL) return 0;
  return 1000000UL / (tH + tL);
}

// --- Normalización ---
uint8_t ColorSensor::map255(uint32_t hz, uint32_t mn, uint32_t mx) {
  if (mx <= mn) return 0;
  long v = map((long)hz, (long)mn, (long)mx, 0, 255);
  if (v < 0) v = 0; if (v > 255) v = 255;
  return (uint8_t)v;
}

// --- Calibraciones ---
void ColorSensor::calibrateBlack() {
  uint32_t r = readHz('R'), g = readHz('G'), b = readHz('B');
  minR = r; minG = g; minB = b;
}

void ColorSensor::calibrateWhite() {
  uint32_t r = readHz('R'), g = readHz('G'), b = readHz('B');
  maxR = r; maxG = g; maxB = b;
}

// --- Lectura RGB en 0..255 ---
void ColorSensor::readRGB(uint8_t& R, uint8_t& G, uint8_t& B) {
  uint32_t rHz = readHz('R');
  uint32_t gHz = readHz('G');
  uint32_t bHz = readHz('B');

  R = map255(rHz, minR, maxR);
  G = map255(gHz, minG, maxG);
  B = map255(bHz, minB, maxB);
}

// --- Conversión RGB → HSV ---
ColorSensor::HSV ColorSensor::rgb2hsv(uint8_t R, uint8_t G, uint8_t B) {
  float r=R/255.0, g=G/255.0, b=B/255.0;
  float mx = max(r, max(g,b)), mn = min(r, min(g,b)), d = mx - mn;
  HSV o; o.v = mx; o.s = (mx==0) ? 0 : d/mx;

  if (d == 0) o.h = 0;
  else if (mx == r) o.h = fmod(((g-b)/d),6.0)*60;
  else if (mx == g) o.h = (((b-r)/d)+2.0)*60;
  else              o.h = (((r-g)/d)+4.0)*60;
  if (o.h < 0) o.h += 360;
  return o;
}

// --- Clasificación de color ---
String ColorSensor::classifyColor(uint8_t R, uint8_t G, uint8_t B) {
  HSV x = rgb2hsv(R,G,B);

  if (x.s < 0.2 && x.v > 0.8) return "Blanco";
  if (x.v < 0.2) return "Negro";

  if (x.h < 15 || x.h >= 345) return "Rojo";
  if (x.h >= 15 && x.h < 45)  return "Naranja";
  if (x.h >= 45 && x.h < 75)  return "Amarillo";
  if (x.h >= 90 && x.h < 150) return "Verde";
  if (x.h >= 180 && x.h < 210) return "Celeste";
  if (x.h >= 210 && x.h < 270) return "Azul";
  if (x.h >= 270 && x.h < 330) return "Violeta";

  return "Desconocido";
}


