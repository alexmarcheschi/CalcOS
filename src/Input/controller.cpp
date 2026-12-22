#include <Arduino.h>
#include <cctype>
#include <string>
#include <set>

#include "Display/display.h" 
#include "../ALUOperations/calculator.h"

#include "../HUD/menu_settings.h"
#include "../HUD/menu_sections.h"
#include "../Connectivity/ble.h"
#include "../Languages/localizations.h"

#include "../AI/ai.h"
#include "../RAM/temp_memory.h"

using namespace std;

bool isinmenu = false;

int menucurrentindex = 0;
const int maxmenuindex = 5;

bool is_number(const std::string& s)
{
    std::string::const_iterator it = s.begin();
    while (it != s.end() && std::isdigit(static_cast<unsigned char>(*it))) ++it;
    return !s.empty() && it == s.end();
}

bool is_sign(const std::string& s)
{
    return s == "+" || s == "-" || s == "*" || s == "/" || s == "^" ||
           s == "^2" || s == "sqr" || s == "log" || s == "sin" || s == "cos" ||
           s == "ln" || s == "tg" || s == "tan" || s == "(" || s == ")" ||
           s == "sqrt" || s == "asin" || s == "acos" || s == "atan" ||
           s == "exp" || s == "int(" || s == "," || s == "\n";
}

bool IsAlphabetLetter(const std::string& s) {
    static const std::set<std::string> alphabet = {
        "a", "b", "c", "d", "f", "g", "h", "i", "j", "k", "l", "m", 
        "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"
    };
    
    return alphabet.find(s) != alphabet.end() ||
           (s.size() == 1 && std::isalpha(static_cast<unsigned char>(s[0])));
}

//Calculator

void Number(int Number){
    string NStrg = to_string(Number);

    if(GetMenuOption() == "calc"){
        MountExpression(NStrg.c_str());
    }
    else if(GetMenuOption() == "ai_expression_assembler"){
        CalculatorModeAssembleFunction(NStrg.c_str());
    }
    else if(GetMenuOption() == "input"){
        UpdateInputText_CutomWord(NStrg);
    }
}

void Sign(string Sign){
    if(GetMenuOption() == "calc"){
        MountExpression(Sign == "sqr" ? "^2" : Sign);
    }
    else if(GetMenuOption() == "input"){
        if(Sign == "^"){
            DeleteInputText();
        }
        else if(Sign == "space"){
            UpdateInputText_CutomWord(" ");
        }
        else{
            UpdateInputText_CutomWord(Sign);
        }
    }
    else if(GetMenuOption() == "ai_expression_assembler"){
        CalculatorModeAssembleFunction(Sign.c_str());
    }
}

void Equal(){
    if(GetMenuOption() == "calc"){
        if (GetCurrentExpression().empty()) return;
        DrawCalculatorMenu();
        AddExpressionToVector();
        CalculatorModeMoveUpText();
        CalculatorModeResetRenderResult();
        BeginResolveExpression();
        ClearCurrentExpression();
    }
    if(GetMenuOption() == "btle_chat"){
        if(IsBLEConnected()) DrawInputText(GetDialogString(BLE_CHAT_INPUT), "ble_chat");
    }
    else if(GetMenuOption() == "input" && GetTypeInput() == "ble_chat"){
        const string message = GetCurrentInput();
        if(SendBLEChatMessage(message)){
            AddBLEChatMessage(GetDialogString(BLE_CHAT_YOU), message);
        }
        DrawBLEChatScreen(GetBLEPeerAddress());
    }
    else if(GetMenuOption() == "input" && GetTypeInput() == "integral"){
        const string expression = GetCurrentInput();
        DrawCalculatorMenu();
        SetCurrentExpression(expression);
        AddExpressionToVector();
        CalculatorModeMoveUpText();
        CalculatorModeResetRenderResult();
        BeginResolveExpression();
        ClearCurrentExpression();
    }
    else if(GetMenuOption() == "input" && GetTypeInput() == "integral_indefinite"){
        MountAIRequest("Find the indefinite integral of " + GetCurrentInput() +
                       " with respect to x. Return the antiderivative and a brief explanation.");
    }
    else if(GetMenuOption() == "ai_expression_assembler"){
        MountAIRequest(GetAIFunction() + "Full study the function and give me the result with a detailed explanation of the steps to solve it.");
    }
}

void Shift(){
    if(GetMenuOption() == "calc"){
        const bool enableShift = !GetShifted();
        SetShifted(enableShift);
        if (enableShift) DrawShiftIcon();
        else UnDrawShiftIcon();
    }

    if(GetMenuOption() == "input"){
        UpdateSelectedWordShift();
    }
}

//Controller

void MenuUpdate(){
    isinmenu = true;
    SetMenuOption("menu");
    DrawOptionMenu(menucurrentindex);
}

void MenuBtn(){
    if(GetMenuOption() == "btle" || GetMenuOption() == "btle_chat" ||
       (GetMenuOption() == "input" && GetTypeInput() == "ble_chat")){
        StopBLE();
        isinmenu = false;
        DrawCalculatorMenu();
        return;
    }

    if(GetMenuOption() == "settings"){
        SetMenuOption("menu");
        DrawOptionMenu(menucurrentindex);
    }
    else if(isinmenu){
        isinmenu = false;
        DrawCalculatorMenu();
    }
    else{
        isinmenu = true;
        DrawOptionMenu(menucurrentindex);
        SetMenuOption("menu");
    }
}

void DownArrow(){
    if(GetMenuOption() == "wifi"){
        WifiSelectMenu("down");
    }
    else if(GetMenuOption() == "ai"){
        SelectMenu("down", "ai");
    }
    else if(GetMenuOption() == "function"){
        SelectMenu("down", "functions");
    }
    else if(GetMenuOption() == "integrals"){
        SelectMenu("down", "integrals");
    }
    else if(GetMenuOption() == "input"){
        UpdateInputText_CutomWord(" ");
    }
    else if(GetMenuOption() == "settings"){
        LanguageSettingsSelect("down");
    }
}

void UpArrow(){
    if(GetMenuOption() == "wifi"){
        WifiSelectMenu("up");
    }
    else if(GetMenuOption() == "input"){
        if(GetTypeInput() == "wifi"){
            ConnectingScreen(GetIndexWifiSelected());
        }
        else if(GetTypeInput() == "ai"){
            MountAIRequest(GetCurrentInput());
        }
        else if(GetTypeInput() == "integral" || GetTypeInput() == "integral_indefinite"){
            Equal();
        }
    }
    else if(GetMenuOption() == "ai"){
        SelectMenu("up", "ai");
    }
    else if(GetMenuOption() == "function"){
        SelectMenu("up", "functions");
    }
    else if(GetMenuOption() == "integrals"){
        SelectMenu("up", "integrals");
    }
    else if(GetMenuOption() == "calc"){
        CalculatorModeDeleteLast();
    }
    else if(GetMenuOption() == "settings"){
        LanguageSettingsSelect("up");
    }
    
}

void LeftArrow(){
    if(GetMenuOption() == "calc"){
        
    }
    else if(GetMenuOption() == "menu"){
        if(menucurrentindex > 0){
            menucurrentindex--;
        }
        MenuUpdate();
    }
    if(GetMenuOption() == "input"){
        UpdateSelectedWordLeft();
    }
}

void RightArrow(){
    if(GetMenuOption() == "menu"){
        if(menucurrentindex < maxmenuindex){
            menucurrentindex++;
        }
        MenuUpdate();
    }
    if(GetMenuOption() == "input"){
        UpdateSelectedWordRight();
    }
    
}

void Enter(){
    if(GetMenuOption() == "btle_chat"){
        if(IsBLEConnected()) DrawInputText(GetDialogString(BLE_CHAT_INPUT), "ble_chat");
    }
    else if(GetMenuOption() == "input" && GetTypeInput() == "ble_chat"){
        const string message = GetCurrentInput();
        if(SendBLEChatMessage(message)){
            AddBLEChatMessage(GetDialogString(BLE_CHAT_YOU), message);
        }
        DrawBLEChatScreen(GetBLEPeerAddress());
    }
    else if(GetMenuOption() == "menu"){
        if(GetDoneScanning()){
            EnterEvent(menucurrentindex);
        }
        else{
            
        }
    }
    else if(GetMenuOption() == "wifi"){
        WifiSelectMenu("enter");
    }
    else if(GetMenuOption() == "wifi_connected"){
        DisconnectToWifi();
        ChildWifi();
    }
    else if(GetMenuOption() == "input"){
        UpdateInputText();
    }
    else if(GetMenuOption() == "ai"){
        SelectMenu("enter", "ai");
    }
    else if(GetMenuOption() == "function"){
        SelectMenu("enter", "function");
    }
    else if(GetMenuOption() == "integrals"){
        SelectMenu("enter", "integrals");
    }
    else if(GetMenuOption() == "settings"){
        LanguageSettingsSelect("enter");
    }
    if(GetMenuOption() == "ai_response"){
        MountMenuOptions(105, 49, 120, 120, AILogo, "AI", TFT_PURPLE, 120, "MENU", 0x05824a, true, true);
    }
}

void Back(){

}

void ReciveInputMatrix(string Input){
    if (Input == "up") UpArrow();
    else if (Input == "down") DownArrow();
    else if (Input == "left") LeftArrow();
    else if (Input == "right") RightArrow();
    else if (Input == "menu") MenuBtn();
    else if (Input == "enter") Enter();
    else if (Input == "space") Sign("space");
    else if (Input == "equal") Equal();
    else if (Input == "shift") Shift();
    else if (Input == "del") DeleteCharacterExpression();
    else if (Input == "pi") Sign("pi");
    else if (Input == "ans") Sign("ans");
    else if (Input == ".") Sign(".");
    else if (Input == "e" || Input == "x") Sign(Input);
    else if (GetMenuOption() == "input" && Input.size() == 1) Sign(Input);
    else if (is_number(Input)) Number(stoi(Input));
    else if (is_sign(Input) || IsAlphabetLetter(Input)) Sign(Input);
}

void MultiBoxDialogInputCases(int CaseNumber, string ID){
    
    switch (CaseNumber)
    {
    case 0:
        if(ID == "ai"){
            DrawFunctionMenu();
        }
        else if(ID == "function"){
            DrawAIExpressionAssembler();
        }
        else if(ID == "integrals"){
            DrawInputText("int(f(x),a,b)", "integral");
        }
        break;

    case 1:
        if(ID == "ai"){
            
        }
        else if(ID == "integrals"){
            DrawInputText("f(x)", "integral_indefinite");
        }
        break;
    case 2:
        //
        break;
    case 3:
        if(ID == "ai"){
         DrawInputText("Scrivi Qualcosa...", "ai");
        }
         break;
    case 4:
        //
         break;
    case 5:
        //
         break;
    case 6:
        //
         break;
    case 7:
        //
         break;
    default:
        break;
    }
}

void ReciveInputMatrixShifted(string Input){
    
}
