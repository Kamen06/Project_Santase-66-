
#include <iostream>
#include "Home.h"
#include "RenderOnScreen.h"
#include "Structs.h"
#include <windows.h>
#include "GameLogic.h"


int main()
{
    SetConsoleOutputCP(CP_UTF8);
    srand(time(0));
    Settings settings;
    settings.neededPointsToWin = 11;
    settings.marriagePoints = 20;
    settings.trumpMarriagePoints = 40;
    settings.showPoints = true;
    settings.lastTrickWins = true;
    startGame(settings);

    return 0;
}