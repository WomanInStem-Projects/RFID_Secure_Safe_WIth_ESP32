#pragma once
#include "config.h"

// Card IDs vary in length, so keep the length alongside the ID itself.
struct Card {
  byte size = 0;
  byte data[10] = {};
};

// Keep the approved cards in memory until the board resets.
class AccessList {
 public:
  bool contains(const Card& card) const;
  bool add(const Card& card);
 private:
  Card cards[config::capacity];
  size_t count = 0;
};
