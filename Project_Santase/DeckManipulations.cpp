#include <cstdlib>
#include <iostream>
#include "Structs.h"
#include "Env.h"

bool isChangeNinePossible(GameInfo& game) {
    if (game.player1Hand.currentNumber != game.player2Hand.currentNumber || game.deck.size == MAX_CARDS_IN_DECK_AFTER_DEAL || game.deck.size<MIN_CARDS_TO_CHANGE_NINE) {
        std::cout << "You cannot do this operation now! You should be the first to play in the trick!\n";
        std::cout << "Atleast one trick must be played!" << std::endl;
        return false;
    }
    std::cout << "Player " << (game.playerTurn == P1 ? "1" : "2") << " changed 9!" << std::endl;
    return true;
}
void changeNine(GameInfo& game) {
    Card tempNineTrumpCard;
    Hand& hand = game.playerTurn == P1 ? game.player1Hand : game.player2Hand;
    int positionOfNine;

    bool isChangePossible = false;
    for (size_t i = 0; i < hand.currentNumber; i++)
    {
        if (hand.cards[i].rank == Rank::NINE && hand.cards[i].suit == game.trump) {
            tempNineTrumpCard = hand.cards[i];
            hand.cards[i] = game.deck.cards[0];
            game.deck.cards[0] = tempNineTrumpCard;
            isChangePossible = true;
        }
    }
    if (!isChangePossible)
    {
        std::cout << "Change isn't possible!" << std::endl;
    }
}
void drawCard(Hand& hand, Deck& deck) {
    if (hand.currentNumber < MAX_CARDS_IN_HAND) {
        if (deck.size > 0) {
            hand.cards[hand.currentNumber] = deck.cards[deck.size - 1];
            deck.size--;
            hand.currentNumber++;
           
        }
    }
}
void initDeck(Deck& deck) {
    deck.size = 0;

    for (int suit = 0; suit < NUMBER_OF_SUITS; suit++) {
        for (int rank = 0; rank < NUMBER_OF_RANKS; rank++) {
            deck.cards[deck.size].suit = (Suit)suit;
            deck.cards[deck.size].rank = (Rank)rank;
            deck.size++;
        }
    }
}
void deckShuffle(Deck& deck) {

    for (size_t k = 0; k < 3; k++) //We shuffle 3 times for better mix of the deck
    {
        for (int i = 0; i < deck.size; i++) {
            int j = rand() % deck.size;
            Card temp = deck.cards[i];
            deck.cards[i] = deck.cards[j];
            deck.cards[j] = temp;
        }
    }
}
void dealCards(Hand& player1Hand, Hand& player2Hand, Deck& deck) {

    drawCard(player1Hand, deck);
    drawCard(player1Hand, deck);
    drawCard(player1Hand, deck);

    drawCard(player2Hand, deck);
    drawCard(player2Hand, deck);
    drawCard(player2Hand, deck);

    drawCard(player1Hand, deck);
    drawCard(player1Hand, deck);
    drawCard(player1Hand, deck);

    drawCard(player2Hand, deck);
    drawCard(player2Hand, deck);
    drawCard(player2Hand, deck);

}
void setTrumpSuit(GameInfo& game) {
    game.trump = game.deck.cards[game.deck.size - 1].suit;
    Card trumpCard = game.deck.cards[game.deck.size - 1];
    for (size_t i = game.deck.size - 1; i >= 1; i--)
    {
        game.deck.cards[i] = game.deck.cards[i - 1];
    }
    game.deck.cards[0] = trumpCard;

}
void removeCardFromHand(Hand& hand, int card) {
    int changes = hand.currentNumber -  1;
    for (size_t i = card; i < changes; i++)
    {
        hand.cards[i] = hand.cards[i + 1];
    }
    hand.currentNumber--;
}