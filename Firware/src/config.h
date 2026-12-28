#pragma once
#include <Arduino.h>

namespace config {
// ESP32 pins for the lights and buzzer, screen, and card reader, in that order.
constexpr int red = 26, green = 21, buzzer = 15;
constexpr int sda = 13, scl = 14;
constexpr int sck = 18, miso = 19, mosi = 23, selectPin = 5, resetPin = 4;
// How long to wait for a reply and how long to show a notice, in milliseconds.
constexpr unsigned long promptMs = 10000, messageMs = 1500;
// Maximum saved cards and maximum bytes in one typed reply.
constexpr size_t capacity = 10, maxLine = 64;
}
