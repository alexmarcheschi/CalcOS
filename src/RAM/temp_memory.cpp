#include <Arduino.h>
#include "temp_memory.h"
#include <vector>
#include <string>

using namespace std;

//Display
vector<string> TextsDisplayed;
vector<string> OperationsDisplayed;

string CurrentDialogSelected = "";
string AIFunctionResolve = "";

void SetAIFunction(string Expression){
    AIFunctionResolve = Expression;
}

string GetAIFunction(){
    return AIFunctionResolve;
}

void SetCurrentDialogSelected(string Dialog){
    CurrentDialogSelected = Dialog;
}

string GetCurrentDialogSelected(){
    return CurrentDialogSelected;
}

vector<string> GetTextDisplayedScreen(){
    return TextsDisplayed;
}

vector<string> GetOperationDisplayedScreen(){
    return OperationsDisplayed;
}

void AddTextDisplayed(string Text){
    TextsDisplayed.push_back(Text);
}

void AddOperationDisplayed(string Operation){
    OperationsDisplayed.insert(OperationsDisplayed.begin(), Operation);
    if (OperationsDisplayed.size() > 10) OperationsDisplayed.pop_back();
}

float Answer = 0;

float GetLatestAnswer(){
    return Answer;
}

void SetLatestAnswer(float Value){
    Answer = Value;
}

//Input
string CurrentInputString = "";

string GetCurrentInput(){
    return CurrentInputString;
}

string SetCurrentInput(string Input){
    CurrentInputString = Input;
    return CurrentInputString;
}

//WiFi
bool IsConnectedToWifi = false;

bool GetIsConnectedToWifi(){
    return IsConnectedToWifi;
}

bool SetIsConnectedToWifi(bool Value){
    IsConnectedToWifi = Value;
    return IsConnectedToWifi;
}

string WifiConnnectedName = "";

string GetWifiConnectedName(){
    return WifiConnnectedName;
}

string SetWifiConnectedName(string WifiName){
    WifiConnnectedName = WifiName;
    return WifiConnnectedName;
}

//Actions
bool bIsShifted = false;

bool GetShifted(){
    return bIsShifted;
}

void SetShifted(bool Value){
    bIsShifted = Value;
}
