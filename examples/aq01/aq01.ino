#include <Wire.h>

#include "aq01.h"

namespace {
Aq01 aq01{ Aq01::kDefaultI2cAddress };
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  aq01.Init(&Wire);
}

void loop() {
  Serial.print("TVOC: ");
  Serial.print(aq01.tvoc_mg_m3(), 3);
  Serial.print(" mg/m³, ");

  Serial.print("CH2O: ");
  Serial.print(aq01.ch2o_mg_m3(), 3);
  Serial.print(" mg/m³, ");

  Serial.print("CO2: ");
  Serial.print(aq01.co2_ppm());
  Serial.println(" ppm");

  delay(1000);
}