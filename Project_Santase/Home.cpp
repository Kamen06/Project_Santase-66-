#include <iostream>
#include "Home.h"
#include "StringHandler.h"
#include "RenderOnScreen.h"
#include "GameLogic.h"

const int MAXSIZE = 100;

int isOptionValid(char* str1) {
	if (str1 == nullptr) {
		return -2;
	}
	if (strCompare(str1, "rules")) {
		return 1;
	}
	if (strCompare(str1, "start")) {
		return 2;
	}
	if (strCompare(str1, "settings")) {
		return 3;
	}
	if (strCompare(str1, "quit")) {
		return 4;
	}
	return -1;
}

void renderOptions(Settings& settings) {
	while (true)
	{
		std::cout << "Please choose an option from the listed below:\n" << std::endl;

		std::cout << "rules" << std::endl;
		std::cout << "start" << std::endl;
		std::cout << "settings" << std::endl;
		std::cout << "quit\n" << std::endl;

		char option[MAXSIZE];
		std::cin.getline(option, MAXSIZE);
		cutString(option);
		int optionNumber = isOptionValid(option);

		if (optionNumber == -2) {
			std::cout << "Null pointer error!" << std::endl;
			break;
		}
		while (optionNumber == -1) {
			std::cout << "Please enter a valid option:" << std::endl;
			std::cin.getline(option, MAXSIZE);
			cutString(option);
			optionNumber = isOptionValid(option);
		}

		if (optionNumber == 1) {
			renderRules();
		}
		else if (optionNumber == 2) {
			play(settings);
			
		}
		else if (optionNumber == 3) {
			renderSettingsOptionsMenu(settings);

		}
		else if (optionNumber == 4) {
			std::cout << "THANK YOU FOR PLAYING!";
			break;
		}
	}
}


void showMainMenu(Settings& settings) {
	std::cout << "Welcome to Santase!" << std::endl;
	renderOptions(settings);

}
