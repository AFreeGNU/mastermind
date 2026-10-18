#include <iostream>
#include "game.h"

uint8_t Mastermind::getFeedback(uint16_t guess) {
  return score(guess, m_secret);
}

/* Feedback Mastermind::getFeedback(int p0, int p1, int p2, int p3) { */
/*   uint8_t fb = score(encode(p0, p1, p2, p3), m_secret); */
/*   return unpackFeedback(fb); */
/* } */

void Mastermind::printSecret() {
  std::array<int, NUM_PEGS> secret = decode(m_secret);
  for (int i = 0; i < NUM_PEGS; ++i) {
    std::cout << secret[i] << " ";
  }
  std::cout << "\n";
}

void Mastermind::printFeedback(Feedback feedback) {
  std::cout << "White: " << int(feedback.white) << " Black: " << int(feedback.black) << "\n";
}
