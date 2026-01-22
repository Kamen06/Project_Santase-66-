#pragma once
#include <cstdlib>
#include "Env.h"

enum Suit { H, S, D, C };
enum Rank { NINE , J, Q, K, TEN , A };
enum PlayerTurn { P1 = 1, P2 = 2 };

struct Card {
	Suit suit;
	Rank rank;
};

struct Deck {
	Card cards[MAX_CARDS_IN_DECK];
	int size = MAX_CARDS_IN_DECK;
};

struct Hand { 		
	Card cards[MAX_CARDS_IN_HAND];
	int currentNumber = 0;
	int cardWhichCanBePlayed[MAX_CARDS_IN_HAND]{ -1 };
};

struct Settings {

	int neededPointsToWin = 11;
	int marriagePoints = 20;
	int trumpMarriagePoints = 40;
	bool showPoints = false;
	bool lastTrickWins = false;
};
struct GameInfo {
	Deck deck;
	Hand player1Hand;
	Hand player2Hand;
	Suit trump;
	Card playedCard;
	int player1Points = 0;
	int player2Points = 0;
	int player1RoundPoints = 0;
	int player2RoundPoints = 0;
	PlayerTurn playerTurn = PlayerTurn::P1;
	bool gameClosed = false;
	PlayerTurn whoClosed;
	Settings settings;
	PlayerTurn whoWins;
};