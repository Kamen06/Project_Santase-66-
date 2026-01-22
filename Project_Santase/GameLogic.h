#pragma once

void startGame(Settings& settings);
void play(Settings& settings);
void preRoundPreparations(GameInfo& game);
void setTrumpSuit(GameInfo& game);
PlayerTurn whoTakes(Card firstCard, Card secondCard, GameInfo& game);
bool checkMarriage(GameInfo& game);
int setRankToPoints(Card card);
void playedCardsInTrick(Card firstCard, Card SecondCard, PlayerTurn whoIsFirst);
void close(GameInfo& game, PlayerTurn whoIsFirst);
void dealRoundPointsWhenCardsEnd(GameInfo& game);