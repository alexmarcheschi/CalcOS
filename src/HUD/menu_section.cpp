#include <Arduino.h>
#include <string>

using namespace std;

enum MenuOptions {MENU, WIFI, WIFI_CONNECTED, BTLE, BTLE_CHAT, CALC, INPT, AI, FUNC, INTEGRAL, SETTINGS, AI_EXPRESSION_ASSEMBLER, AI_RESPONSE, NUL};

MenuOptions currentMenuOption = NUL;

void SetMenuOption(const string &Option){
    if (Option == "menu"){
        currentMenuOption = MENU;
    }
    else if (Option == "wifi"){
        currentMenuOption = WIFI;
    }
    else if (Option == "wifi_connected"){
        currentMenuOption = WIFI_CONNECTED;
    }
    else if (Option == "btle"){
        currentMenuOption = BTLE;
    }
    else if (Option == "btle_chat"){
        currentMenuOption = BTLE_CHAT;
    }
    else if (Option == "calc"){
        currentMenuOption = CALC;
    }
    else if (Option == "input"){
        currentMenuOption = INPT;
    }
    else if (Option == "ai"){
        currentMenuOption = AI;
    }
    else if (Option == "function"){
        currentMenuOption = FUNC;
    }
    else if (Option == "integrals"){
        currentMenuOption = INTEGRAL;
    }
    else if (Option == "settings"){
        currentMenuOption = SETTINGS;
    }
    else if (Option == "ai_expression_assembler"){
        currentMenuOption = AI_EXPRESSION_ASSEMBLER;
    }
    else if (Option == "ai_response"){
        currentMenuOption = AI_RESPONSE;
    }
    }
string GetMenuOption(){
    switch (currentMenuOption) {
        case MENU:
            return "menu";
        case WIFI:
            return "wifi";
        case WIFI_CONNECTED:
            return "wifi_connected";
        case BTLE:
            return "btle";
        case BTLE_CHAT:
            return "btle_chat";
        case CALC:
            return "calc";
        case INPT:
            return "input";
        case AI:
            return "ai";
        case FUNC:
            return "function";
        case INTEGRAL:
            return "integrals";
        case SETTINGS:
            return "settings";
        case AI_EXPRESSION_ASSEMBLER:
            return "ai_expression_assembler";
        case AI_RESPONSE:
            return "ai_response";
        default:
            return "unknown";
    }
}
