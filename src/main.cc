#include <iostream>
#include <random>

#include "game.h"
#include "bot.h"

/* void play() { */
/*   std::random_device rd; */
/*   std::mt19937 gen(rd()); */
/*   std::uniform_int_distribution<int> dist(0, 5); */

/*   Mastermind game; */
/*   game.setSecret(dist(gen), dist(gen), dist(gen), dist(gen)); */

/*   while (true) { */
/*     int guess0, guess1, guess2, guess3; */
/*     std::cin >> guess0 >> guess1 >> guess2 >> guess3; */
/*     Feedback fb = game.getFeedback(guess0, guess1, guess2, guess3); */
/*     game.printFeedback(fb); */
/*     if (fb.black == 4) { */
/*       break; */
/*     } */
/*   } */
/* } */

int main() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 5);

  Mastermind game;
  game.setSecret(dist(gen), dist(gen), dist(gen), dist(gen));
  game.printSecret();

  Bot bot;
  int numberGuesses = 0;
  while (true) {
    ++numberGuesses;
    uint16_t guess = bot.getGuess();

    std::array<int, NUM_PEGS> decodedGuess = decode(guess);
    std::cout << decodedGuess[0] << " " << decodedGuess[1] << " " << decodedGuess[2] << " " << decodedGuess[3] << "\n";
    uint8_t fb = game.getFeedback(guess);
    game.printFeedback(unpackFeedback(fb));
    if (unpackFeedback(fb).black == 4) {
      std::cout << "Bot got it correct in " << numberGuesses << " guesses.\n";
      break;
    }
    bot.provideFeedback(fb);
  }
}
