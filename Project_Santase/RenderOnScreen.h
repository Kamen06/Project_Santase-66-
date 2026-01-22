#pragma once
#include "Structs.h"

void printCard(Card& card);
void renderRules();
void renderSettingsOptionsMenu(Settings& settings);
void renderCurrentSettings(Settings settings);
void renderHand(Hand hand);
void renderCurrentGameState(GameInfo& game);
void showPossibleCardsToDraw(GameInfo& game);