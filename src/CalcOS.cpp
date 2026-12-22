//BOOT FILE
#include <Arduino.h>

#include "ALUOperations/operations.h"
#include "Display/display.h"
#include "Input/buttons.h"
#include "Input/controller.h"
#include "HUD/menu_settings.h"
#include "Languages/localizations.h"
#include "Connectivity/ble.h"

#include "RAM/temp_memory.h"

#include <vector>

#include <string>
using namespace std;

int BaudRate = 115200;
const string PatchVersion = "0.1"; //CalcOS Patch Version

vector<string> TextsDisplayed2;
String inputStringDebug = "";

void HardwareSpecificationLoopUpdate(){
    DrawDebugDisplay("Baud Rate: " + to_string(BaudRate) + " bps" + "\n" + "CPU Freq: " + to_string(getCpuFrequencyMhz()) + " MHz" + "\n" + "Heap Free: " + to_string(ESP.getFreeHeap()) + " byte" + "\n" + "RAM Used: " + to_string(ESP.getHeapSize() - ESP.getFreeHeap()) + " byte");
}

void setup() {
  InitDisplay();
  InitDebugDisplay();
  InitTouchScreen();

  Serial.begin(BaudRate);
  PrintLogDisplay(GetDialogString(BOOT_DISPLAY_WELCOME));
  DrawDebugDisplay(GetDialogString(BOOT_DISPLAY_DEBUG_WELCOME));
  PrintLogDisplay(GetDialogString(BOOT_CREATORTAG));
  PrintLogDisplay(GetDialogString(BOOT_WORKINPROGRESS));
  PrintLogDisplay(GetDialogString(BOOT_OS_LOADED));
  PrintLogDisplay("Patch Version: " + PatchVersion);
  char buffer[16];
  Serial.println("====CALC OS LOADED====");

    initbuttons();

  Serial.println(Sum(2, 2));
  Serial.println(Difference(2, 2));
  Serial.println(Multiplication(2, 2));
  Serial.println(Division(2, 2));

  PrintLogDisplay(GetDialogString(BOOT_AWAITINGINSTRUCTIONS));
  delay(1000);
  DrawCalculatorMenu();
  ClearDebugDisplay();
  HardwareSpecificationLoopUpdate();
  //MountMenuOptions();

  //DrawWifiMenu();
  //ChildWifi();

  
  TextsDisplayed2 = GetTextDisplayedScreen();

  for (int i = 0; i < TextsDisplayed2.size(); i++) {
        Serial.println(TextsDisplayed2[i].c_str());
    }
  /*
  MountExpression("2");
  delay(1000);
  MountExpression("+");
  delay(1000);
  MountExpression("2");
  */

}

void loop() {
  delayMicroseconds(20);
  LoopTouchScreen();
  HardwareSpecificationLoopUpdate();
  ScanButtons();
  BLEASCIIReciverLoop();

  while (Serial.available()) {
        char c = Serial.read();

        if (c == '\n') {
            inputStringDebug.trim();

            if (inputStringDebug == "up") {
                UpArrow();
            }
            else if(inputStringDebug == "down"){
              DownArrow();
            }
            else if(inputStringDebug == "left"){
              LeftArrow();
            }
            else if(inputStringDebug == "right"){
              RightArrow();
            }
            else if(inputStringDebug == "menu"){
              MenuBtn();
            }
            else if(inputStringDebug == "enter"){
              Enter();
            }

            inputStringDebug = "";
        } else {
            inputStringDebug += c;
        }
    }

}
