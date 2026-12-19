#include <iostream>
#include <random>
#include <numeric>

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
    std::cout << decodedGuess[0] << " " << decodedGuess[1] << " " << decodedGuess[2] << " " << decodedGuess[3] << "\n";
    uint8_t fb = game.getFeedback(guess);
    // game.printFeedback(unpackFeedback(fb));
    if (unpackFeedback(fb).black == 4) {
      std::cout << "Bot got it correct in " << numberGuesses << " guesses.\n";
      break;
    }
    bot.provideFeedback(fb);
  }
}

void stats() {
  Mastermind game;
  std::array<int, NUM_CODES> attemptList;
  for (int secret = 0; secret < NUM_CODES; ++secret) {
    // std::cout << secret << "\n";
    game.setSecret(secret);
    Bot bot;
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
  }
  double average = static_cast<double>(std::accumulate(attemptList.begin(), attemptList.end(), 0)) / attemptList.size();
  std::cout << average << "\n";
}

int main() {
  stats();
}
