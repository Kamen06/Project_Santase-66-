#pragma once
#include "Structs.h"
void changeSetting(char* setting, Settings& settings);
bool isSettingChoiceValid(const char* choice);
bool isSettingValueValid(char* option, char* value);
int setCharToDigit(char a);
