#pragma once

#ifndef AQ01_H
#define AQ01_H

#include <Wire.h>

#include "easy_i2c.h"

class Aq01 {
 public:
  static constexpr uint8_t kDefaultI2cAddress{0x42};
  explicit constexpr Aq01(uint8_t i2c_address = kDefaultI2cAddress) : i2c_address_(i2c_address) {}
  inline void Init(TwoWire* wire) { wire_ = wire; }
  inline float tvoc_mg_m3() const {
    return easy_i2c::Read<uint16_t>(*wire_, i2c_address_, static_cast<uint8_t>(MemAddress::kTvocMilliMgM3)) * 0.001f;
  }

  inline float ch2o_mg_m3() const {
    return easy_i2c::Read<uint16_t>(*wire_, i2c_address_, static_cast<uint8_t>(MemAddress::kCh2oMilliMgM3)) * 0.001f;
  }

  inline uint16_t co2_ppm() const {
    return easy_i2c::Read<uint16_t>(*wire_, i2c_address_, static_cast<uint8_t>(MemAddress::kCo2Ppm));
  }

 private:
  Aq01() = delete;
  Aq01(const Aq01&) = delete;
  Aq01& operator=(const Aq01&) = delete;

  enum MemAddress : uint8_t {
    kTvocMilliMgM3 = 0x10,
    kCh2oMilliMgM3 = 0x12,
    kCo2Ppm = 0x14,
  };

  uint8_t i2c_address_ = kDefaultI2cAddress;
  TwoWire* wire_ = nullptr;
};

#endif