#include <iostream>
#include "Settings.h"
#include "Structs.h"
#include "DeckManipulations.h"
#include "Env.h"

void cutString(char* str) {
	while (*str != '\0')
	{
		if (*str == ' ')
		{
			*str = '\0';
			break;
		}
		str++;
	}
}

int strCompare(const char* str1, const char* str2 ) {
	

	while (*str1 != '\0' && *str2 != '\0') {
		if (*str1 != *str2) {
			return false;
		}
		str1++; 
		str2++;
	}

	return *str1 == '\0' && *str2 == '\0';

}

void setStrToAnotherStr(char* str1, const char* str2) {
	if (str1 == nullptr || str2 == nullptr)
	{
		std::cout << "Null pointer error!";
		return;
	}
	while (*str2!='\0')
	{
		*str1 = *str2; 
		str1++;
		str2++;
	}
	*str1 = '\0';

}

int isPickedCardValid(GameInfo& game, const char* number,int numberOfCardsInHand) {
	if (number == nullptr) {
		std::cout << "Null pointer error!";
		return -1;
	}
	if (strCompare(number, "enough"))
	{
		return 2;
	}
	else if (strCompare(number, "close"))
	{
		if (game.player1Hand.currentNumber != game.player2Hand.currentNumber ) {
			std::cout << "You cannot close when you are not the first to play in the trick!" << std::endl;
			return-1;
		}
		if (game.deck.size == MAX_CARDS_IN_DECK_AFTER_DEAL)
		{
			std::cout << "You cannot close when no tricks are played!" << std::endl;
			return-1;
		}
		if (game.deck.size < MIN_CARDS_TO_CHANGE_NINE)
		{
			std::cout << "You cannot close when only 2 cards are left in the deck!" << std::endl;
			return-1;

		}
		return 3;
	}
	else if (strCompare(number, "surrender"))
	{
		return 4; 
	}
	else if (strCompare(number, "surrender-forever"))
	{
		return 5;
	}
	else if (strCompare(number, "change-9")) {
		if (!isChangeNinePossible(game)) {
			return -1;
		}
		return 6;
	}
	Hand& hand = game.playerTurn == P1 ? game.player1Hand : game.player2Hand;
	if (*number < '0' || *number>'6')
	{
		return -1;
	}
	
	else if ((*number >= '0' && *number <= '0' + numberOfCardsInHand - 1) && number[1] != '\0')
	{
		return -1;
	}

	int pickedCard = setCharToDigit(*number);

	for (size_t i = 0; i < MAX_CARDS_IN_HAND; i++)
	{
		if (hand.cardWhichCanBePlayed[i] == pickedCard)
		{
			return 1;
		}
	}
	std::cout << "Chose a card from those listed in the \'<\' \'>\'" << std::endl;
	return -1;
}
