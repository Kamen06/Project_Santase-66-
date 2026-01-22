
#include<iostream>
#include "RenderOnScreen.h"
#include "Home.h"
#include "Structs.h"
#include "DeckManipulations.h"
#include "Env.h"
#include "Settings.h"
#include "StringHandler.h"

const int MAXSIZE = 64;

int setRankToPoints(Card card) {
	
	switch (card.rank)
	{
	case Rank::NINE:return 0;
	case Rank::J:return 2;
	case Rank::Q:return 3;
	case Rank::K:return 4;
	case Rank::TEN:return 10;
	case Rank::A:return 11;
	default:
		return -1;
		break;
	}
}

void addPoints(Card firstCard, Card secondCard, GameInfo& game) {
	if (game.playerTurn==P1)
	{
		game.player1Points += setRankToPoints(firstCard);
		game.player1Points += setRankToPoints(secondCard);
	}
	else {
		game.player2Points += setRankToPoints(firstCard);
		game.player2Points += setRankToPoints(secondCard);
	}
	
}

void preRoundPreparations(GameInfo& game) {
	initDeck(game.deck);
	game.playerTurn = (game.whoWins == P1 ? P2 : P1);
	game.player1Hand.currentNumber = 0;
	game.player2Hand.currentNumber = 0;
	game.player1Points = 0;
	game.player2Points = 0;
	deckShuffle(game.deck);
	dealCards(game.player1Hand, game.player2Hand, game.deck);
	setTrumpSuit(game);
}

PlayerTurn whoTakes(Card firstCard, Card secondCard, GameInfo& game) {

	if (firstCard.suit==secondCard.suit)
	{
		if (firstCard.rank>secondCard.rank)
		{
			game.playerTurn = game.playerTurn == P1 ? P2 : P1;
			return game.playerTurn;
		}
		return game.playerTurn;
	}
	else if (secondCard.suit==game.trump)
	{
		return game.playerTurn;
	}
	
	return game.playerTurn = game.playerTurn == P1 ? P2 : P1;;
}

void checkMarriage(GameInfo& game) {
	if (game.player1Hand.currentNumber == game.player2Hand.currentNumber && game.deck.size<MAX_CARDS_IN_DECK_AFTER_DEAL)
	{
		Hand hand = (game.playerTurn == P1 ? game.player1Hand : game.player2Hand);
		int& playerPoints = (game.playerTurn == P1 ? game.player1Points : game.player2Points);
		if (game.playedCard.rank == K)
		{
			for (size_t i = 0; i < hand.currentNumber; i++)
			{
				if (hand.cards[i].rank == Q && hand.cards[i].suit == game.playedCard.suit)
				{
					if (game.playedCard.suit==game.trump)
					{
						std::cout << "Player " << game.playerTurn << " says " << game.settings.trumpMarriagePoints << std::endl;
						playerPoints += game.settings.trumpMarriagePoints;
					}
					else {
						std::cout << "Player " << game.playerTurn << " says " << game.settings.marriagePoints << std::endl;
						playerPoints += game.settings.marriagePoints;
					}
				}
			}
		}
		else if (game.playedCard.rank == Q)
		{
			for (size_t i = 0; i < hand.currentNumber; i++)
			{
				if (hand.cards[i].rank == K && hand.cards[i].suit == game.playedCard.suit)
				{
					if (game.playedCard.suit == game.trump)
					{
						std::cout << "Player " << game.playerTurn << " says " << game.settings.trumpMarriagePoints << std::endl;
						playerPoints += game.settings.trumpMarriagePoints;
					}
					else {
						std::cout << "Player " << game.playerTurn << " says " << game.settings.marriagePoints << std::endl;
						playerPoints += game.settings.marriagePoints;
					}
				}
			}
		}

	}
}

void close(GameInfo& game, PlayerTurn whoIsFirst) {
	game.gameClosed = true;
	std::cout << std::endl;
	std::cout << "Player " << (whoIsFirst == P1 ? "1" : "2") << " closed the game" << std::endl;
	std::cout << std::endl;
}

void playCard(GameInfo& game, char* pickedCard) {

	int numberOfPickedCard = setCharToDigit(*pickedCard);
	game.playedCard = game.playerTurn == P1 ? game.player1Hand.cards[numberOfPickedCard] : game.player2Hand.cards[numberOfPickedCard];
	checkMarriage(game);
	removeCardFromHand(game.playerTurn == P1 ? game.player1Hand : game.player2Hand, numberOfPickedCard);
	std::cout << "Player " << game.playerTurn << " played ";
	printCard(game.playedCard);
	std::cout << std::endl;
}

bool doesRoundContinue(GameInfo& game) {
	if (game.player1Hand.currentNumber != 0 ) {
		return true;
	}
}

void dealRoundPointWhenEnough(GameInfo& game) {
	int& player1points = (game.playerTurn == P1 ? game.player1Points : game.player2Points);
	int& player2points = (game.playerTurn == P1 ? game.player2Points : game.player1Points);
	int& player1roundPoint = (game.playerTurn == P1 ? game.player1RoundPoints : game.player2RoundPoints);
	int& player2roundPoint = (game.playerTurn == P1 ? game.player2RoundPoints : game.player1RoundPoints);
	PlayerTurn playerWhoSaidEnough = game.playerTurn;
	

	if (game.gameClosed)
	{
		if (playerWhoSaidEnough != game.whoClosed)
		{
			if (player1points < 66)
			{
				player2roundPoint += 3;
				game.whoWins = game.playerTurn == P1 ? P2 : P1;
			}
			else { 
				player1roundPoint += 3;
				game.whoWins = game.playerTurn == P1 ? P1 : P2;
			}
		}
		else if (player1points >= 66)
		{
			if (player2points == 0)
			{
				player1roundPoint += 3;
				game.whoWins = game.playerTurn == P1 ? P1 : P2;
			}
			else if (player2points < 33)
			{
				player1roundPoint += 2;
				game.whoWins = game.playerTurn == P1 ? P1 : P2;
			}
			else
			{
				player1roundPoint += 1;
				game.whoWins = game.playerTurn == P1 ? P1 : P2;
			}
		}
		else if (player1points < 66) {
			player2roundPoint += 3;
			game.whoWins = game.playerTurn == P1 ? P2 : P1;
		}
	}
	else if (player1points >= 66)
	{
		if (player2points == 0)
		{
			player1roundPoint += 3;
			game.whoWins = game.playerTurn == P1 ? P1 : P2;
		}
		else if (player2points < 33)
		{
			player1roundPoint += 2;
			game.whoWins = game.playerTurn == P1 ? P1 : P2;
		}
		else
		{
			player1roundPoint += 1;
			game.whoWins = game.playerTurn == P1 ? P1 : P2;
		}
	}
	else {
		player2roundPoint += 3;
		game.whoWins = game.playerTurn == P1 ? P2 : P1;
	}
}

void dealRoundPointWhenSurrender(GameInfo& game) {

	int& surrendedPlayerPoints = game.playerTurn == P1 ? game.player1Points : game.player2Points;
	int& otherPlayerRoundPoints = game.playerTurn == P1 ? game.player2RoundPoints : game.player1RoundPoints;


	if (surrendedPlayerPoints == 0) {
		otherPlayerRoundPoints += 3;
		
	}
	else if (surrendedPlayerPoints < 33) {
		otherPlayerRoundPoints += 2;
	}
	else {
		otherPlayerRoundPoints += 1;
	}
	game.whoWins = game.playerTurn == P1 ? P2 : P1;
}

void dealRoundPointsWhenCardsEnd(GameInfo& game) {
	int& winnerRoundPoints = (game.playerTurn == P1 ? game.player1RoundPoints : game.player2RoundPoints);
	int& loserPlayerRoundPoints = (game.playerTurn == P1 ? game.player2RoundPoints : game.player1RoundPoints);
	int loserPoints = (game.playerTurn == P1 ? game.player2Points : game.player1Points);
	int& winnerPoints = (game.playerTurn == P1 ? game.player1Points : game.player2Points);

	if (game.settings.lastTrickWins)
	{
		if (loserPoints == 0)
		{
			winnerRoundPoints += 3;
		}
		else if (loserPoints < 33)
		{
			winnerRoundPoints += 2;
		}
		else
		{
			winnerRoundPoints += 1;
		}
	}
	else {
		winnerPoints += 10;
		if (winnerPoints > loserPoints)
		{
			if (loserPoints == 0)
			{
				winnerRoundPoints += 3;
			}
			else if (loserPoints < 33)
			{
				winnerRoundPoints += 2;
			}
			else
			{
				winnerRoundPoints += 1;
			}
		}
		else if(winnerPoints < loserPoints) {
			if (winnerPoints < 33)
			{
				loserPlayerRoundPoints += 2;
			}
			else
			{
				loserPlayerRoundPoints += 1;
			}
		}
	}
}

void playedCardsInTrick(Card firstCard, Card SecondCard,PlayerTurn whoIsFirst) {
	std::cout << "Player " << (whoIsFirst == P1 ? "1" : "2") << " played ";
	printCard(firstCard);
	std::cout << std::endl;
	std::cout << "Player " << (whoIsFirst == P1 ? "2" : "1") << " played ";
	printCard(SecondCard);
	std::cout << std::endl;
}

int startRound(GameInfo& game) {
	
	preRoundPreparations(game);
	char pickedCard[MAXSIZE];
	int numberOfTrick = 1;
	while (doesRoundContinue(game))
	{
		renderCurrentGameState(game);
		showPossibleCardsToDraw(game);
		PlayerTurn whoIsFirst = game.playerTurn;
		int numberOfCardsInHand = game.playerTurn == P1 ? game.player1Hand.currentNumber : game.player2Hand.currentNumber;
		std::cin.getline(pickedCard, MAXSIZE);
		std::cout << std::endl;
		int command = isPickedCardValid(game, pickedCard, numberOfCardsInHand);
		while (command == -1) {
			std::cout << "Pick a valid option: \n";
			std::cin.getline(pickedCard, MAXSIZE) ;
			std::cout << std::endl;
			command = isPickedCardValid(game, pickedCard, numberOfCardsInHand);
		}
		if (command == 2) { return 2; } //enough
		else if (command == 3) { 
			close(game,whoIsFirst);
			continue;
		} //close
		else if (command == 4) { return 4; } //surrender
		else if (command == 5) { return 5; } //surrender-forever
		else if (command == 6) {
			changeNine(game);
			continue;
		}
		playCard(game, pickedCard);
		numberOfCardsInHand--;
		int numberOfPickedCard = setCharToDigit(pickedCard[0]);
		Card firstPlayedCard = game.playedCard;
		game.playerTurn = (game.playerTurn == P1 ? P2 : P1);

		// here starts secondPlayer's trick
		renderCurrentGameState(game);
		showPossibleCardsToDraw(game);
		numberOfCardsInHand = game.playerTurn == P1 ? game.player1Hand.currentNumber : game.player2Hand.currentNumber;
		std::cin.getline(pickedCard, MAXSIZE);
		std::cout << std::endl;
		command = isPickedCardValid(game, pickedCard, numberOfCardsInHand);
		while (command==-1) {
			std::cout << "Pick a valid option: \n";
			std::cin.getline(pickedCard, MAXSIZE);
			std::cout << std::endl;
			command = isPickedCardValid(game, pickedCard, numberOfCardsInHand);
		}
		if (command == 2) { return 2; } //enough
		else if (command == 4) { return 4; } //surrender
		else if (command == 5) { return 5; } //surrender-forever
		playCard(game, pickedCard);
		Card secondPlayedCard = game.playedCard;
		game.playerTurn = whoTakes(firstPlayedCard, secondPlayedCard, game);
		addPoints(firstPlayedCard, secondPlayedCard, game);
		drawCard((game.playerTurn == P1 ? game.player1Hand : game.player2Hand), game.deck);
		drawCard((game.playerTurn == P1 ? game.player2Hand : game.player1Hand), game.deck);
		std::cout << std::endl;
		std::cout << "------------Trick number " << numberOfTrick << " has ended!!!------------" << std::endl;
		numberOfTrick++;
		std::cout << std::endl;
		playedCardsInTrick(firstPlayedCard, secondPlayedCard,whoIsFirst);
		if (game.player1Hand.currentNumber == 0)
		{
			return 7; 
			
		}
		

	}
}

void play(Settings& settings) {
	GameInfo game;
	game.settings = settings;
	while (game.player1Points < game.settings.neededPointsToWin || game.player2RoundPoints < game.settings.neededPointsToWin)
	{
		std::cout << "A NEW ROUND HAS BEGUN!!!\n";

		int action = startRound(game);
		if (action == 2) {
			dealRoundPointWhenEnough(game);
		} 
		else if (action == 4) {
			dealRoundPointWhenSurrender(game);
			
		}
		else if (action == 5) {
			game.whoWins = (game.playerTurn == P1 ? P2 : P1);
			break;
		}
		else if (action == 7) {
			dealRoundPointsWhenCardsEnd(game);
		}

		std::cout << "Player " << (game.whoWins == P1 ? "1 " : "2 ") << "wins the round. They now have "
			<< (game.whoWins == P1 ? game.player1RoundPoints : game.player2RoundPoints);
		std::cout << std::endl;
		std::cout << std::endl;
		
	}
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << "-----------------------------------------------------------" << std::endl;
	std::cout << "CONGRATULATIONS " << (game.whoWins == P1 ? "PLAYER 1. " : "PLAYER 2. ") <<"YOU WON THE GAME OF SANTASE (66)!!!" << std::endl;

	std::cout << std::endl;
	std::cout << std::endl;
}

void startGame(Settings& settings) {
	showMainMenu(settings);
	
}
