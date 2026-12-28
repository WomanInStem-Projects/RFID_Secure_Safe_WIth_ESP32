#include "Access.h"

// Check each saved card until both the ID length and every byte match.
bool AccessList::contains(const Card& card) const {
  for (size_t i = 0; i < count; ++i) {
    if (cards[i].size == card.size &&
        memcmp(cards[i].data, card.data, card.size) == 0) return true;
  }
  return false;
}

// Reject invalid IDs, duplicates and cards that would exceed the list limit.
bool AccessList::add(const Card& card) {
  if (!card.size || card.size > sizeof card.data ||
      count >= config::capacity || contains(card)) return false;
  // Save the card in the next free spot, then increase the number of saved cards.
  cards[count++] = card;
  return true;
}
