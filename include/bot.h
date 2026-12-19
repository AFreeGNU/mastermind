#include <array>
#include <vector>
#include <cstdint>
#include <numeric>

#include "utils.h"

#pragma once

class Bot {
  public:
    struct Score {
      int minMax;
      int sumSquare;
      bool inPossibleSecrets;
    };

    Bot() : m_possibleSecrets(NUM_CODES) {
      std::iota(m_possibleSecrets.begin(), m_possibleSecrets.end(), 0);
      m_firstGuessLookup = findBestGuesses();
    }

    uint16_t getGuess();
    void provideFeedback(uint8_t fb);
    std::vector<uint16_t> findBestGuesses();
    void clear();

  private:
    void updatePossibleSecrets();
    void calculateBuckets();
    Score scoreGuess(uint16_t guess, bool inPossibleSecrets);
    bool better(const Score& a, const Score& b);
    bool equal(const Score& a, const Score& b);
    uint16_t drawRandom(const std::vector<uint16_t>& v);

    std::vector<uint16_t> m_firstGuessLookup;
    uint16_t m_currentGuess;
    uint8_t m_currentFeedback;
    std::vector<uint16_t> m_possibleSecrets;
    std::array<std::array<uint16_t, NUM_BUCKETS>, NUM_CODES> m_buckets{};
};
