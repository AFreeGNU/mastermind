#include <algorithm>
#include <stdexcept>
#include <random>
#include <limits>

#include "bot.h"

void Bot::calculateBuckets() {
  std::fill(m_buckets.begin(), m_buckets.end(), std::array<uint16_t, NUM_BUCKETS>{});
  for (int guess = 0; guess < NUM_CODES; ++guess) {
    for (const int& secret : m_possibleSecrets) {
      // const uint8_t fb = score(guess, secret);
      const uint8_t fb = scoreLookup[guess][secret];
      m_buckets[guess][fb] += 1;
    }
  }
}

std::vector<uint16_t> Bot::findBestGuesses() {
  calculateBuckets();

  std::array<bool, NUM_CODES> isPossible{};
  for (uint16_t s : m_possibleSecrets) isPossible[s] = true;

  Score bestScore = { std::numeric_limits<int>::max(), std::numeric_limits<int>::max(), false };
  float previousFeedback = 0.0;
  std::vector<uint16_t> bestGuesses;
  for (int guess = 0; guess < NUM_CODES; ++guess) {
    const Score score = scoreGuess(guess, isPossible[guess]);
    if (better(score, bestScore)) {
      bestScore = score;
      bestGuesses.clear();
    }
    if (equal(score, bestScore)) {
      bestGuesses.push_back(guess);
    }
  }
  if (bestGuesses.empty()) {
    throw std::runtime_error("findBestGuessMinMax(): bestGuesses is empty");
  }
  return bestGuesses;
}

Bot::Score Bot::scoreGuess(uint16_t guess, bool inPossibleSecrets) {
  const std::array<uint16_t, NUM_BUCKETS>& guessBuckets = m_buckets[guess];
  const auto maxIter = std::max_element(guessBuckets.begin(), guessBuckets.end());
  const uint16_t minMax = *maxIter;
  int sumSquare = 0;
  for (uint16_t entries : m_buckets[guess]) {
    sumSquare += entries * entries;
  }
  return { minMax, sumSquare, inPossibleSecrets };
}

bool Bot::better(const Bot::Score& a, const Bot::Score& b) {
  if (a.minMax != b.minMax) return a.minMax < b.minMax;
  if (a.sumSquare != b.sumSquare) return a.sumSquare < b.sumSquare;
  return a.inPossibleSecrets && !b.inPossibleSecrets;
}

bool Bot::equal(const Bot::Score& a, const Bot::Score& b) {
  return (a.minMax == b.minMax) && (a.sumSquare == b.sumSquare) && (a.inPossibleSecrets == b.inPossibleSecrets);
}

uint16_t Bot::drawRandom(const std::vector<uint16_t>& vector)
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, vector.size() - 1);
    return vector[dist(rng)];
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
  if (m_possibleSecrets.size() == NUM_CODES) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, m_firstGuessLookup.size() - 1);
    m_currentGuess = m_firstGuessLookup[dist(gen)];
    return m_currentGuess;
  }
  if (m_possibleSecrets.size() == 1) {
    return m_possibleSecrets[0];
  } else if (m_possibleSecrets.empty()) {
    throw std::runtime_error("getGuess(): possibleSecrets is empty");
  }
  const std::vector<uint16_t> bestGuesses = findBestGuesses();
  m_currentGuess = drawRandom(bestGuesses);
  return m_currentGuess;
}

void Bot::provideFeedback(uint8_t fb) {
  m_currentFeedback = fb;
  updatePossibleSecrets();
}

void Bot::clear() {
  m_possibleSecrets.resize(NUM_CODES);
  std::iota(m_possibleSecrets.begin(), m_possibleSecrets.end(), 0);
}
