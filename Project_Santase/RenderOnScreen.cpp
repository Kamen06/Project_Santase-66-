#include <iostream>
#include "RenderOnScreen.h"
#include "Structs.h"
#include "Settings.h"

const int MAXSIZE = 64;

void printCard(Card& card) {
    switch (card.rank) {
    case Rank::NINE: std::cout << "9"; break;
    case Rank::J:    std::cout << "J"; break;
    case Rank::Q:    std::cout << "Q"; break;
    case Rank::K:    std::cout << "K"; break;
    case Rank::TEN:  std::cout << "10"; break;
    case Rank::A:    std::cout << "A"; break;
    }

    switch (card.suit) {
    case Suit::H: std::cout <<"\033[31m"<<"\xE2\x99\xA5"<<" "; break;
    case Suit::S: std::cout << "\033[97m" << "\xE2\x99\xA0"<<" "; break;
    case Suit::D: std::cout << "\033[31m" << "\xE2\x99\xA6"<<" "; break;
    case Suit::C: std::cout << "\033[97m" << "\xE2\x99\xA3"<<" "; break;
    }
    std::cout << "\033[37m";
}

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

    std::cout << "The first player to reach 11 game points wins the match.\n\n\n\n";
    
}

void renderCurrentSettings(Settings settings) {
    std::cout << "1. Target round points to win - " << settings.neededPointsToWin << std::endl;
    std::cout << "2. Marriage points non-trump - " << settings.marriagePoints << std::endl;
    std::cout << "3. Marriage points trump - " << settings.trumpMarriagePoints << std::endl;
    std::cout << "4. Show player points - " << (settings.showPoints == false ? "[off]": "[on]") << std::endl;
    std::cout << "5. Last trick wins - " << (settings.lastTrickWins == false ? "[off]": "[on]") << std::endl;
    std::cout << "6. Back" <<std::endl;
    
} 

void renderSettingsOptionsMenu(Settings& settings) {
    std::cout << "Current settings:" << std::endl;
    renderCurrentSettings(settings);
    std::cout << "Pick the number of the setting you want to change: ";

    char choice[MAXSIZE];
    std::cin.getline(choice, MAXSIZE);
    
    while (!isSettingChoiceValid(choice))
    {
        std::cout << "Please enter a valid option:" << std::endl;
        std::cin.getline(choice, MAXSIZE);
    }
    
    changeSetting(choice, settings);


}

void renderHand(Hand hand) {
    std::cout << '[';
    for (size_t i = 0; i < hand.currentNumber; i++)
    {
        printCard(hand.cards[i]);
    }
    std::cout << ']'<<"\n" << std::endl;

}

void renderCurrentGameState(GameInfo& game) {
    std::cout << "Trump card is: ";
    printCard(game.deck.cards[0]);
    std::cout << std::endl;
    std::cout << "Its player " << game.playerTurn << "'s turn. Their hand is: " << std::endl;
    renderHand(game.playerTurn == P1 ? game.player1Hand : game.player2Hand);
    int points = game.playerTurn == P1 ? game.player1Points : game.player2Points;
    if (game.settings.showPoints)
    {
        std::cout << "Player " << game.playerTurn << " has " << points << " points" << std::endl;
    }
    
}

void showPossibleCardsToDraw(GameInfo& game) {
    
    std::cout << "Enter the number of the card you want to play < ";
    Hand& hand = game.playerTurn == P1 ? game.player1Hand : game.player2Hand;
    for (size_t i = 0; i < hand.currentNumber; i++)
    {
        hand.cardWhichCanBePlayed[i] = -1;
    } //setting the array to default values
    if (game.gameClosed && game.player1Hand.currentNumber != game.player2Hand.currentNumber) {
        bool hasSuit = false;
        for (size_t i = 0; i < hand.currentNumber; i++)
        {
            if (game.playedCard.suit==hand.cards[i].suit)
            {
                std::cout << i << ' ';
                hand.cardWhichCanBePlayed[i] = i;
                hasSuit = true;
            }
        }
        if (!hasSuit) {
            bool hasTrump = false;
            for (size_t i = 0; i < hand.currentNumber; i++)
            {
                if (hand.cards[i].suit == game.trump) {
                    hasTrump = true;
                    std::cout << i << ' ';
                    hand.cardWhichCanBePlayed[i] = i;
                }
            }
            if (!hasTrump) {
                for (size_t i = 0; i < hand.currentNumber; i++)
                {
                    std::cout << i << ' ';
                    hand.cardWhichCanBePlayed[i] = i;
                }
            }
        }

    }
    else{
        for (size_t i = 0; i < hand.currentNumber; i++)
        {
            std::cout << i << ' ';
            hand.cardWhichCanBePlayed[i] = i;
        }
    }
    std::cout << ">\n";
    std::cout << "Or you can chose one of the options: \nenough"<<(game.gameClosed==false? "\nclose": "") << "\nsurrender \nsurrender-forever \nchange - 9\n";
}
