#ifndef MENU_SETTINGS_H
#define MENU_SETTINGS_H

void DrawOptionMenu(int IndexToDraw);
void DrawLanguageSettings();
void LanguageSettingsSelect(string Action);
void DrawWifiMenu();
void ChildWifi();
void EnterEvent(int CurrentIndex);
void WifiSelectMenu(string Action);
void SetDoneScanning(bool Value);
int GetIndexWifiSelected();
void ConnectingScreen(int IndexWifiSelected);
void DrawFunctionMenu();

bool GetDoneScanning();

#endif
