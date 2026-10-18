#include "utils.h"

std::array<int, NUM_PEGS> decode(uint16_t c) {
  std::array<int, NUM_PEGS> pegs;
  for (int i = 0; i < NUM_PEGS; ++i) {
    pegs[i] = c % NUM_COLORS;
    c /= NUM_COLORS;
  }
  return pegs;
}

uint8_t score(uint16_t guess, uint16_t secret) {
  std::array<int, NUM_PEGS> g = decode(guess);
  std::array<int, NUM_PEGS> s = decode(secret);

  int black = 0;
  std::array<int, NUM_COLORS> gCount{}, sCount{};

  for (int i = 0; i < NUM_PEGS; ++i) {
    if (g[i] == s[i]) {
      ++black;
    } else {
      ++gCount[g[i]];
      ++sCount[s[i]];
    }
  }

  int allMatches = 0;
  for (int c = 0; c < NUM_COLORS; ++c)
    allMatches += std::min(gCount[c], sCount[c]);

  Feedback fb = { static_cast<uint8_t>(black), static_cast<uint8_t>(allMatches) };
  return packFeedback(fb);
}
