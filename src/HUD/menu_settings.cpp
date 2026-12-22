#include <Arduino.h>
#include <vector>

#include "../Connectivity/wifi.h"
#include "../Display/display.h"
#include "../Connectivity/ble.h"
#include "menu_sections.h"
#include "../AI/ai.h"
#include "../Languages/localizations.h"

#include "../RAM/temp_memory.h"

void DrawOptionMenu(int IndexToDraw){
    string MenuOptionTitle = "MENU";
    uint16_t TitleMenuColor = 0x05824a;



    switch(IndexToDraw){
        case 0:
            //               __POS__ __SIZE__
            MountMenuOptions(113, 87, 84, 60, WifiLogo, GetDialogString(WIFI_MENU_TITLE), TFT_BLUE, 134, MenuOptionTitle, TitleMenuColor, false, true);
            break;
        case 1:
            MountMenuOptions(105, 49, 120, 120, BluetoothLowEnergy, GetDialogString(BLE_MENU_TITLE), TFT_CYAN, 42, MenuOptionTitle, TitleMenuColor, true, true);
            break;
        case 2:
            MountMenuOptions(105, 49, 120, 120, MathEngineLogo, GetDialogString(MATH_ENGINE_MENU_TITLE), TFT_GREEN, 39, MenuOptionTitle, TitleMenuColor, true, true);
            break;
        case 3:
            MountMenuOptions(105, 49, 120, 120, AILogo, GetDialogString(AI_MENU_TITLE), TFT_PURPLE, 120, MenuOptionTitle, TitleMenuColor, true, true);
            break;
        case 4:
            MountMenuOptions(105, 49, 120, 120, nullptr, GetDialogString(SETTINGS_MENU_TITLE), TFT_YELLOW, 118, MenuOptionTitle, TitleMenuColor, true, true);
            break;
        case 5:
            MountMenuOptions(105, 49, 120, 120, GraphTest, "3D GraphTest", TFT_ORANGE, 120, MenuOptionTitle, TitleMenuColor, true, false);
            break;
    }
}

//Language begin
int SelectedLanguageOption = 0;

static void RenderLanguageSettings(){
    SetMenuOption("settings");
    ClearDisplay();
    DrawBorderline();
    DrawCenteredText(GetDialogString(SETTINGS_MENU_TITLE), 160, 8, 280, TFT_YELLOW, 1);
    DrawCenteredText(GetDialogString(LANGUAGE_SETTINGS_TITLE), 160, 35, 280, TFT_WHITE, 2);
    DrawRecangle(69, 79, 194, 30, TFT_WHITE);
    DrawRecangle(69, 122, 194, 30, TFT_WHITE);
    DrawCenteredText(GetDialogString(LANGUAGE_ENGLISH), 166, 87, 182, TFT_WHITE, 2);
    DrawCenteredText(GetDialogString(LANGUAGE_ITALIAN), 166, 130, 182, TFT_WHITE, 2);
    PrintToDisplayAtLocation(SelectedLanguageOption == 0 ? ">" : " ", 55, 87, TFT_WHITE, TFT_BLACK, false, 2);
    PrintToDisplayAtLocation(SelectedLanguageOption == 1 ? ">" : " ", 55, 130, TFT_WHITE, TFT_BLACK, false, 2);
}

void DrawLanguageSettings(){
    SelectedLanguageOption = static_cast<int>(SelectedLanguage);
    RenderLanguageSettings();
}

//Language End

void DrawSettingsMenu(){
    SetMenuOption("settings");
    ClearDisplay();
    DrawBorderline();
    PrintLogDisplay(GetDialogString(SETTINGS_MENU_TITLE));

    DrawMultilineSelection(4, 18, 25, 69, 74, 52, {GetDialogString(LANGUAGE_SETTINGS_TITLE),GetDialogString(AI_SERVER_SETUP)});
}

void LanguageSettingsSelect(string Action){
    if(Action == "up" && SelectedLanguageOption > 0){
        SelectedLanguageOption--;
    }
    else if(Action == "down" && SelectedLanguageOption < 1){
        SelectedLanguageOption++;
    }
    else if(Action == "enter"){
        SetLanguage(static_cast<Languages>(SelectedLanguageOption));
    }
    RenderLanguageSettings();
}

//===WiFi

int WifiScannedSize = 0;
bool DoneScanning = true;
const int MaxVisibleWifiNetworks = 7;

bool GetDoneScanning(){
    return DoneScanning;
}

bool SetDoneScanning(bool Value){
    DoneScanning = Value;
    return DoneScanning;
}

void DrawWifiMenu(){

    SetDoneScanning(true);
    ClearDisplay();

    DrawBorderline();
    DrawCenteredText("Wi-Fi", 160, 8, 280, TFT_BLUE, 1);
}

int IndexWifiSelected = 0;
int AxisSelectedYPos = 52;

std::vector<String> WifiList;

void ChildWifi(){
    SetMenuOption("wifi");
    IndexWifiSelected = 0;
    AxisSelectedYPos = 52;
    DrawWifiMenu();
    int X_BeginDrawList_Rect = 69;
    int Y_BeginDrawList_Rect = 18;

    int X_BeginDrawList_Text = 74;
    int Y_BeginDrawList_Text = 25;

    DrawCenteredText(GetDialogString(WIFI_MENU_SCANNING), 160, 109, 290, TFT_BLUE, 2);
    SetDoneScanning(false);
    std::vector<String> WifiScannedList = ScanWifi();
    WifiList = WifiScannedList;
    WifiScannedSize = static_cast<int>(WifiScannedList.size());
    if (WifiScannedSize > MaxVisibleWifiNetworks) {
        WifiScannedSize = MaxVisibleWifiNetworks;
    }
    DoneScanning = true;

    DrawWifiMenu();

    for(int i = 0; i < WifiScannedList.size() && i < MaxVisibleWifiNetworks; i++){
        Y_BeginDrawList_Rect = (Y_BeginDrawList_Rect + 27);
        Y_BeginDrawList_Text = (Y_BeginDrawList_Text + 27);
        DrawRecangle(X_BeginDrawList_Rect, Y_BeginDrawList_Rect, 194, 21, 0xFFFF);
        PrintToDisplayAtLocation(WifiScannedList[i].c_str(), X_BeginDrawList_Text, Y_BeginDrawList_Text, TFT_WHITE, TFT_BLACK, false, 1);
    }

    if (WifiScannedList.empty()) {
        DrawCenteredText(GetDialogString(WiFi_NotFound), 160, 109, 290, TFT_BLUE, 1);
    } else {
        PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, TFT_WHITE, TFT_BLACK, false, 1);
    }
    SetDoneScanning(true);

}

void AlreadyConnected(){
    DrawWifiMenu();

    SetMenuOption("wifi_connected");
    string DialogAlreadyConnected = GetDialogString(Wifi_Connected_At);
    DialogAlreadyConnected.append(GetWifiConnectedName().c_str());

    DrawCenteredText(DialogAlreadyConnected, 160, 109, 290, TFT_BLUE, 1);

    DrawCenteredText(GetDialogString(WIFI_Press_Enter_to_Disconnect), 160, 190, 300, TFT_RED, 1);
    DrawCenteredText(GetDialogString(WIFI_Press_Menu_to_Return), 160, 210, 300, TFT_GREEN, 1);
}

void ConnectSuccess(){

    //PrintToDisplayAtLocation("Connesso!", 52, 109, TFT_GREEN, TFT_BLACK, false, 0);
    DrawSuccessText(GetDialogString(Wifi_Connection_Success));
    SetMenuOption("menu");
    SetIsConnectedToWifi(true);
}

void ConnectFail(){
    DisconnectToWifi();
    //PrintToDisplayAtLocation("Fallito!", 52, 109, TFT_RED, TFT_BLACK, false, 1);
    DrawErrorScreen(GetDialogString(Wifi_Connection_Failed));
}

void ConnectingScreen(int IndexToConnect){
    if (IndexToConnect < 0 || IndexToConnect >= static_cast<int>(WifiList.size())) {
        ChildWifi();
        return;
    }

    const string wifiPassword = GetCurrentInput();
    DrawWifiMenu();

    string DialogConnecting = GetDialogString(Wifi_Connecting_to);
    DialogConnecting.append(WifiList[IndexToConnect].c_str());

    DrawCenteredText(DialogConnecting, 160, 109, 290, TFT_BLUE, 1);

    int ResultConnection = ConnectToWifi(IndexToConnect, wifiPassword.c_str());

    if(ResultConnection == 3){
        ConnectSuccess();
        delay(2000);
        DrawOptionMenu(0);
    }
    else {
        ConnectFail();
        delay(2000);
        DrawOptionMenu(0);
    }
}

int GetIndexWifiSelected(){
    return IndexWifiSelected;
}

void WifiSelectMenu(string Action){
    if(DoneScanning){
            if(Action == "down"){
                Serial.println("Triggered down");
                const int selectableWifiCount = WifiScannedSize < MaxVisibleWifiNetworks ? WifiScannedSize : MaxVisibleWifiNetworks;
                if (IndexWifiSelected < (selectableWifiCount - 1)){
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, 0x0, 0x0, true, 1);
                    AxisSelectedYPos = (AxisSelectedYPos + 27);
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, TFT_WHITE, TFT_BLACK, false, 1);
                    IndexWifiSelected++;
                }
            }
            else if(Action == "up"){
                Serial.println("Triggered up");
                if(IndexWifiSelected > 0){
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, 0x0, 0x0, true, 1);
                    AxisSelectedYPos = (AxisSelectedYPos - 27);
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, TFT_WHITE, TFT_BLACK, false, 1);
                    IndexWifiSelected--;
                }
            }
            else if(Action == "enter"){
                Serial.println("Triggered");
                if (IndexWifiSelected >= 0 && IndexWifiSelected < WifiScannedSize && IndexWifiSelected < static_cast<int>(WifiList.size())) {
                    DrawInputText(GetDialogString(PASSWORD_TEXT), "wifi");
                }
            }
      }
    }
//===WiFi End

void DrawBLEMenu(){
    DrawBLEChatWaitingScreen();
    InitBLE();
}

//AI MENU

void DrawAIErrorNoWifi(){
    DrawErrorScreen(GetDialogString(Wifi_connection_required));
    delay(2000);
    DrawOptionMenu(3);
}

void DrawAIMenu(){
    ClearDisplay();
    if(!GetIsConnectedToWifi()){
        DrawAIErrorNoWifi();
    }
    else{
        DrawBorderline();
        SetMenuOption("ai");
        DrawCenteredText(GetDialogString(AI_MENU_TITLE), 160, 8, 280, TFT_PURPLE, 2);
        DrawMultilineSelection(4, 18, 25, 69, 74, 52, {GetDialogString(FUNCTION), GetDialogString(INTEGRALS), GetDialogString(EQUATIONS), GetDialogString(FREECHAT)});
    }
}

void DrawFunctionMenu(){
    ClearDisplay();

    DrawBorderline();
    SetMenuOption("function");
    DrawCenteredText(GetDialogString(FUNCTION_MENU_TITLE), 160, 8, 280, TFT_PURPLE, 2);

    DrawMultilineSelection(5, 18, 25, 69, 74, 52, {GetDialogString(FUNCTION_FULLSTUDY), GetDialogString(DERIVATE), GetDialogString(GRAPH), GetDialogString(FREECHAT), GetDialogString(BACK_TEXT)});
}

void DrawIntegralMenu(){
    ClearDisplay();

    DrawBorderline();
    SetMenuOption("integrals");
    DrawCenteredText(GetDialogString(INTEGRAL_MENU_TITLE), 160, 8, 280, TFT_PURPLE, 2);

    DrawMultilineSelection(4, 18, 25, 69, 74, 52, {GetDialogString(INTEGRAL_DEFINED), GetDialogString(INTEGRAL_UNDEFINED), GetDialogString(FREECHAT), GetDialogString(BACK_TEXT)});
}


void EnterEvent(int CurrentIndex){
    switch(CurrentIndex){
        case 0:
            if(!GetIsConnectedToWifi()){
                ChildWifi();
            }
            else{
                AlreadyConnected();
            }
            break;
        case 1:
            DrawBLEMenu();
            break;
        case 2:
            DrawErrorScreen(GetDialogString(TBD_TEXT));
            break;
        case 3:
            DrawAIMenu();
            break;
        case 4:
            DrawLanguageSettings();
            break;
        case 5:
            LoadGraph3DTest();
            break;
    }
}
