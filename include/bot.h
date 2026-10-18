#include <array>
#include <vector>
#include <cstdint>
#include <numeric>

#include "utils.h"

#pragma once

class Bot {
  public:
    Bot() : m_possibleSecrets(NUM_CODES) {
      std::iota(m_possibleSecrets.begin(), m_possibleSecrets.end(), 0);
    }

    uint16_t getGuess();
    void provideFeedback(uint8_t fb);

  private:
    void updatePossibleSecrets();
    void calculateBuckets();
    void findBestGuessMinMax();

    uint16_t m_currentGuess;
    uint8_t m_currentFeedback;
    std::vector<uint16_t> m_possibleSecrets;
    std::array<std::array<uint16_t, NUM_BUCKETS>, NUM_CODES> m_buckets{};
    std::array<std::vector<uint16_t>, NUM_BUCKETS> m_survivingBuckets;
};
