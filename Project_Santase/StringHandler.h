#pragma once
#include "Structs.h"
void cutString(char* str);
int strCompare(const char* str1, const char* str2);
void setStrToAnotherStr(char* str1, const char* str2);
int isPickedCardValid(GameInfo& game, const char* number, int numberOfCardsInHand);