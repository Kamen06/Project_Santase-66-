#include <iostream>
#include "StringHandler.h"
#include "Structs.h"


const int MAXSIZE = 64;

bool isSettingValueValid(const char* choice,const char* value) {
    if (choice[0] == '1' || choice[0] == '2' || choice[0] == '3') {
        while (*value!='\0')
        {
            if (*value < '0' || *value>'9') {
                return false;
            }
            value++;
        }
        return true;
    }
    else if (choice[0] == '4' || choice[0] == '5') {
        if (strCompare(value,"off"))
        {
            return true;
        }
        else if (strCompare(value, "on")) {
            return true;
        }
        return false;
    }
    else if (choice[0] == '6') {
        return true;
    }
    else {
        return false;
    }
    
}

int setCharToDigit(char a) {
    switch (a){
        case '0':return 0;
        case '1':return 1;
        case '2':return 2;
        case '3':return 3;
        case '4':return 4;
        case '5':return 5;
        case '6':return 6;
        case '7':return 7;
        case '8':return 8;
        case '9':return 9;
    
        default:
            return -1;
    }
}

void changeSetting(char* choice, Settings& settings) {
    if (choice == nullptr) {
        std::cout<<"Null pointer error" << std::endl;
        return;
    }
    if (choice[0] == '6') {
        return;
    }
    char value[MAXSIZE];
    std::cout << "Enter the desired value: " << std::endl;
    std::cin.getline(value, MAXSIZE);
    char* valueCopy = value;
      
    while(!isSettingValueValid(choice,valueCopy)) {

        std::cout << "Please enter a valid option:" << std::endl;
        std::cin.getline(value, MAXSIZE);
    }

    if (choice[0] == '1')
    {
        int roundPoints = 0;
        while (*valueCopy != '\0')
        {
            roundPoints = roundPoints * 10 + setCharToDigit(*valueCopy);
            valueCopy++;
        }
        settings.neededPointsToWin = roundPoints;
    }
    else if (choice[0] == '2' || choice[0] == '3') {
        int pointOfMarriage = 0;
        while (*valueCopy != '\0')
        {
            pointOfMarriage = pointOfMarriage * 10 + setCharToDigit(*valueCopy);
            valueCopy++;
        }
        if (choice[0] == '2') {
            settings.marriagePoints = pointOfMarriage;
        }
        else if (choice[0] == '3') {
            settings.trumpMarriagePoints = pointOfMarriage;
        }
        std::cout << settings.trumpMarriagePoints;
    }
    else if (choice[0] == '4') {
        if (strCompare(value, "off")) {
            settings.showPoints = false;
        }
        else if (strCompare(value, "on")) {
            settings.showPoints = true;
        }
    }
    else if (choice[0] == '5') {
        if (strCompare(value, "off")) {
            settings.lastTrickWins = false;
        }
        else if (strCompare(value, "on")) {
            settings.lastTrickWins = true;
        }
    }
}

bool isSettingChoiceValid(const char* choice) {
    if (choice[0] != '1' && choice[0] != '2' && choice[0] != '3' && choice[0] != '4' && choice[0] != '5' && choice[0]!='6')
    {
        return false;
    }
    else if ((choice[0] == '1' || choice[0] == '2' || choice[0] == '3' || choice[0] == '4' || choice[0] == '5' || choice[0] == '6')&& choice[1]!='\0')
    {
        return false;
    }

    return true;
}