#include <string>
#include <vector>
using namespace std;


bool GetIsConnectedToWifi();
bool SetIsConnectedToWifi(bool Value);
vector<string> GetTextDisplayedScreen();
vector<string> GetOperationDisplayedScreen();
    
void AddTextDisplayed(string Text);
void AddOperationDisplayed(string Operation);
string GetWifiConnectedName();
string SetWifiConnectedName(string WifiName);
string GetCurrentInput();
string SetCurrentInput(string Input);

string GetAIFunction();
void SetAIFunction(string Expression);

void SetCurrentDialogSelected(string Dialog);
string GetCurrentDialogSelected();

float GetLatestAnswer();
void SetLatestAnswer(float Value);

bool GetShifted();
void SetShifted(bool Value);
