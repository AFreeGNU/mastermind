#include <algorithm>

#include "bot.h"

void Bot::calculateBuckets() {
  std::fill(m_buckets.begin(), m_buckets.end(), std::array<uint16_t, NUM_BUCKETS>{});
  for (int guess = 0; guess < NUM_CODES; ++guess) {
    for (const int& secret : m_possibleSecrets) {
      const uint8_t fb = score(guess, secret);
      m_buckets[guess][fb] += 1;
    }
  }
}

void Bot::findBestGuessMinMax() {
  calculateBuckets();
  uint16_t bestGuess = NUM_CODES;
  uint16_t bestScore = NUM_CODES;
  for (int guess = 0; guess < NUM_CODES; ++guess) {
    const auto maxIter = std::max_element(m_buckets[guess].begin(), m_buckets[guess].end());
    const uint16_t maxValue = *maxIter;
    if (maxValue < bestScore && maxValue != 0) {
      bestScore = maxValue;
      bestGuess = guess;
    }
  }
  m_currentGuess = bestGuess;
}

void Bot::updatePossibleSecrets() {
  std::vector<uint16_t> survivingSecrets;
  for (const int& secret : m_possibleSecrets) {
    const uint8_t fb = score(m_currentGuess, secret);
    if (fb == m_currentFeedback) {
      survivingSecrets.push_back(secret);
    }
  }
  m_possibleSecrets = survivingSecrets;
}

uint16_t Bot::getGuess() {
  findBestGuessMinMax();
  return m_currentGuess;
}

void Bot::provideFeedback(uint8_t fb) {
  m_currentFeedback = fb;
  updatePossibleSecrets();
}
