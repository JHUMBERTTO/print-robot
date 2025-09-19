#pragma once
#include <Arduino.h>

class ColorSensor {
public:
  // --- Tipos auxiliares ---
  struct Pins { uint8_t s0, s1, s2, s3, out; };
  enum Scale : uint8_t { S2=2, S20=20, S100=100 };
  struct HSV { float h, s, v; };

  // --- Constructor ---
  ColorSensor(Pins p, Scale s=S20);

  // --- API pública ---
  void begin();
  void setScale(Scale s);
  void calibrateBlack();
  void calibrateWhite();
  void readRGB(uint8_t& R, uint8_t& G, uint8_t& B);

  HSV rgb2hsv(uint8_t R, uint8_t G, uint8_t B);
  String classifyColor(uint8_t R, uint8_t G, uint8_t B);

private:
  // --- Datos internos ---
  Pins  pins_;
  Scale scale_;
  uint32_t minR = 200,   minG = 200,   minB = 200;
  uint32_t maxR = 25000, maxG = 25000, maxB = 25000;

  // --- Helpers ---
  void     setFilter(char c);
  uint32_t readHz(char c);
  uint8_t  map255(uint32_t hz, uint32_t mn, uint32_t mx);
};




