#include <iostream>
#include "Rules.h"

void renderRules() {

    std::cout << "=== SANTASE (66) - RULES ===\n\n";

    std::cout << "Santase is a two-player card game played with 24 cards:\n";
    std::cout << "A, 10, K, Q, J and 9 from each suit.\n\n";

    std::cout << "Card strength (from strongest to weakest):\n";
    std::cout << "A, 10, K, Q, J, 9\n\n";

    std::cout << "Card values:\n";
    std::cout << "A = 11, 10 = 10, K = 4, Q = 3, J = 2, 9 = 0\n\n";

    std::cout << "Each player receives 6 cards. One card is revealed to determine\n";
    std::cout << "the trump suit. The remaining cards form the stock.\n\n";

    std::cout << "Players play tricks. The stronger card wins the trick.\n";
    std::cout << "The winner takes the points from both cards and draws first from the stock.\n\n";

    std::cout << "Marriage (King + Queen of the same suit):\n";
    std::cout << "- 20 points for non-trump suit\n";
    std::cout << "- 40 points for trump suit\n";
    std::cout << "A marriage can be declared only if the player has won at least one trick.\n\n";

    std::cout << "The last trick gives +10 points (if enabled).\n\n";

    std::cout << "A player may close the stock. After that, strict rules apply:\n";
    std::cout << "players must follow suit or play a trump card if possible.\n\n";

    std::cout << "A round ends when cards are exhausted or a player stops the round\n";
    std::cout << "claiming 66 points.\n\n";

    std::cout << "The first player to reach 11 game points wins the match.\n\n";
}