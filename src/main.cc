#include <iostream>
#include <random>
#include <numeric>
#include <algorithm>

#include "game.h"
#include "bot.h"

void play() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 5);

  Mastermind game;
  game.setSecret(dist(gen), dist(gen), dist(gen), dist(gen));

  while (true) {
    int guess0, guess1, guess2, guess3; 
    std::cin >> guess0 >> guess1 >> guess2 >> guess3; 
    Feedback fb = unpackFeedback(game.getFeedback(encode(guess0, guess1, guess2, guess3)));
    std::cout << int(fb.white) << " " << int(fb.black) << "\n";
    if (fb.black == 4) {
      break;
    }
  }
}

void run() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 5);

  Mastermind game;
  // int p0 = dist(gen);
  // int p1 = dist(gen);
  // int p2 = dist(gen);
  // int p3 = dist(gen);
  // std::cout << "Secret: " << p0 << " " << p1 << " " << p2 << " " << p3 << "\n";
  game.setSecret(0, 0, 0, 0);

  Bot bot;
  int numberGuesses = 0;
  while (true) {
    ++numberGuesses;
    uint16_t guess = bot.getGuess();

    std::array<int, NUM_PEGS> decodedGuess = decode(guess);
    // std::cout << decodedGuess[0] << " " << decodedGuess[1] << " " << decodedGuess[2] << " " << decodedGuess[3] << "\n";
    uint8_t fb = game.getFeedback(guess);
    // game.printFeedback(unpackFeedback(fb));
    if (unpackFeedback(fb).black == 4) {
      std::cout << "Bot got it correct in " << numberGuesses << " guesses.\n";
      break;
    }
    bot.provideFeedback(fb);
  }
}

std::array<int, NUM_CODES> stats() {
  Mastermind game;
  Bot bot;
  std::array<int, NUM_CODES> attemptList;
  for (int secret = 0; secret < NUM_CODES; ++secret) {
    game.setSecret(secret);
    int numberGuesses = 0;
    while (true) {
      ++numberGuesses;
      uint16_t guess = bot.getGuess();
      std::array<int, NUM_PEGS> decodedGuess = decode(guess);
      uint8_t fb = game.getFeedback(guess);
      if (unpackFeedback(fb).black == 4) {
        break;
      }
      bot.provideFeedback(fb);
    }
    attemptList[secret] = numberGuesses;
    bot.clear();
  }
  // double average = static_cast<double>(std::accumulate(attemptList.begin(), attemptList.end(), 0)) / attemptList.size();
  // std::cout << average << "\n";
  // const auto maxIter = std::max_element(attemptList.begin(), attemptList.end());
  // const auto minIter = std::min_element(attemptList.begin(), attemptList.end());
  // const uint16_t maxElement = *maxIter;
  // const uint16_t minElement = *minIter;
  // std::cout << "min " << int(minElement) << " max " << int(maxElement) << "\n";
  return attemptList;
}

int main() {
  std::array<int, NUM_CODES> globalAttemptList{0};
  for (int i = 0; i < 1000; ++i) {
    std::array<int, NUM_CODES> attemptList = stats();
    for (std::size_t j = 0; j < attemptList.size(); ++j)
      globalAttemptList[j] += attemptList[j];
  }
  double average = static_cast<double>(std::accumulate(globalAttemptList.begin(), globalAttemptList.end(), 0)) / globalAttemptList.size();
  std::cout << average / 1000.0 << "\n";
  const auto maxIter = std::max_element(globalAttemptList.begin(), globalAttemptList.end());
  const auto minIter = std::min_element(globalAttemptList.begin(), globalAttemptList.end());
  const uint16_t maxElement = *maxIter;
  const uint16_t minElement = *minIter;
  std::cout << "Worst average: " << maxElement / 1000.0 << "\n";
  std::cout << "Best average: " << minElement / 1000.0 << "\n";
  const uint16_t maxIndex = static_cast<uint16_t>(std::distance(globalAttemptList.begin(), maxIter));
  const uint16_t minIndex = static_cast<uint16_t>(std::distance(globalAttemptList.begin(), minIter));
  std::array<int, NUM_PEGS> worstSecret = decode(maxIndex);
  std::array<int, NUM_PEGS> bestSecret = decode(minIndex);
  std::cout << "Worst secret: " << worstSecret[0] << " " << worstSecret[1] << " " << worstSecret[2] << " " << worstSecret[3] << "\n";
  std::cout << "Best secret: " << bestSecret[0] << " " << bestSecret[1] << " " << bestSecret[2] << " " << bestSecret[3] << "\n";
}
