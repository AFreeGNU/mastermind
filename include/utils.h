#include <cstdint>
#include <array>
#include <cmath>

#pragma once

constexpr int NUM_COLORS = 6;
constexpr int NUM_PEGS = 4;
constexpr int NUM_CODES = std::pow(NUM_COLORS, NUM_PEGS);
constexpr int NUM_BUCKETS = 25;

constexpr uint16_t encode(int p0, int p1, int p2, int p3) {
  return static_cast<uint16_t>(p0 + NUM_COLORS * (p1 + NUM_COLORS * (p2 + NUM_COLORS * p3)));
}

std::array<int, NUM_PEGS> decode(uint16_t c);

struct Feedback {
  uint8_t black;
  uint8_t white;
};

constexpr uint8_t packFeedback(Feedback fb) {
  return fb.black * (NUM_PEGS + 1) + fb.white;
}

constexpr Feedback unpackFeedback(uint8_t fb) {
  uint8_t black = fb / (NUM_PEGS + 1);
  uint8_t white = fb % (NUM_PEGS + 1);
  return { black, white };
}

uint8_t score(uint16_t guess, uint16_t secret);

inline const std::array<std::array<uint8_t, NUM_CODES>, NUM_CODES> scoreLookup = [] {
  std::array<std::array<uint8_t, NUM_CODES>, NUM_CODES> scoreLookup;
  for (uint16_t guess = 0; guess < NUM_CODES; ++guess) {
    for (uint16_t secret = 0; secret < NUM_CODES; ++secret) {
      scoreLookup[guess][secret] = score(guess, secret);
    }
  }
  return scoreLookup;
}();
