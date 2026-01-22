#pragma once

void initDeck(Deck& deck);
void deckShuffle(Deck& deck);
void drawCard(Hand& hand, Deck& deck);
void dealCards(Hand& player1Hand, Hand& player2Hand, Deck& deck);
void setTrumpSuit(GameInfo& game);
void removeCardFromHand(Hand& hand, int card);
void changeNine(GameInfo& game);
bool isChangeNinePossible(GameInfo& game);