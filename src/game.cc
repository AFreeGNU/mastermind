#include "game.h"

uint8_t Mastermind::getFeedback(uint16_t guess) {
  return score(guess, m_secret);
}
