#include <cstdint>

#include "utils.h"

#pragma once

class Mastermind {
  public:
    void setSecret(uint16_t secret) { m_secret = secret; };
    void setSecret(int p0, int p1, int p2, int p3) { m_secret = encode(p0, p1, p2, p3); };

    uint16_t getSecret() { return m_secret; };
    uint8_t getFeedback(uint16_t guess);

    void printSecret();
    void printFeedback(Feedback feedback);

  private:
    uint16_t m_secret;
};
