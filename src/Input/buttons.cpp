#include <Arduino.h>

#include "controller.h"
#include "../Display/display.h" //DEBUG ONLY
#include <Adafruit_MCP23X17.h>
#include "buttons.h"

#include "../RAM/temp_memory.h" 
#include "../HUD/menu_sections.h"

Adafruit_MCP23X17 mcp;

TwoWire I2C_Buttons = TwoWire(1);

const int NUM_ROWS = 6;
const int NUM_COLS = 6;

const int rowPins[NUM_ROWS] = {0, 1, 2, 3, 4, 5}; 
const int colPins[NUM_COLS] = {8, 9, 10, 11, 12, 13};

bool buttonStates[NUM_ROWS][NUM_COLS] = {false};

const char* keyMap[NUM_ROWS][NUM_COLS] = {
  {"shift", "(", ")", "^", "up", "menu"},
  {"sqrt", "sqr", "ln", "left", "enter", "right"},
  {"/", "7", "8", "9", "down", "sin"},
  {"*", "4", "5", "6", "tbd", "cos"},
  {"-", "1", "2", "3", "tbd", "tg"},
  {"+", "0", ".", "pi", "ans", "equal"}
};

const char* keyMap_Shifted[NUM_ROWS][NUM_COLS] = {
  {"shift", "(", ")", "^", "up", "menu"},
  {"sqrt", "sqr", "exp", "left", "enter", "right"},
  {"/", "7", "8", "9", "down", "asin"},
  {"*", "4", "5", "6", "int(", "acos"},
  {"-", "1", "2", "3", "tbd", ","},
  {"+", "0", ".", "int(", "x", "equal"}
};

const char* keyMap_Keyboard[NUM_ROWS][NUM_COLS] = {
  {"shift", "left", "enter", "right", "^", "menu"},
  {"a", "b", "c", "d", "e", "f"},
  {"g", "h", "i", "j", "k", "l"},
  {"m", "n", "o", "p", "q", "r"},
  {"s", "t", "u", "v", "w", "x"},
  {"y", "z", "space", "\n", "down", "up"}
};

const char* keyMap_KeyboardUpper[NUM_ROWS][NUM_COLS] = {
  {"shift", "left", "enter", "right", "^", "menu"},
  {"A", "B", "C", "D", "E", "F"},
  {"G", "H", "I", "J", "K", "L"},
  {"M", "N", "O", "P", "Q", "R"},
  {"S", "T", "U", "V", "W", "X"},
  {"Y", "Z", "space", "\n", "down", "up"}
};

const char* keyMap_KeyboardNumbers[NUM_ROWS][NUM_COLS] = {
  {"shift", "left", "enter", "right", "^", "menu"},
  {"1", "2", "3", "4", "5", "6"},
  {"7", "8", "9", "0", ".", ","},
  {"+", "-", "*", "/", "=", ":"},
  {"(", ")", "!", "?", "'", "\""},
  {"space", "space", "space", "\n", "down", "up"}
};

const char* keyMap_KeyboardSymbols[NUM_ROWS][NUM_COLS] = {
  {"shift", "left", "enter", "right", "^", "menu"},
  {"@", "#", "$", "%", "&", "^"},
  {"*", "(", ")", "_", "-", "+"},
  {"=", "[", "]", "{", "}", "\\"},
  {":", ";", "'", "\"", ",", "."},
  {"/", "?", "space", "\n", "down", "up"}
};

const char* keyMap_Ai[NUM_ROWS][NUM_COLS] = {
  {"x", "(", ")", "^", "del", "menu"},
  {"sqrt", "sqr", "ln", "left", "enter", "right"},
  {"/", "7", "8", "9", "intdef", "sin"},
  {"*", "4", "5", "6", "tbd", "cos"},
  {"-", "1", "2", "3", "tbd", "tg"},
  {"+", "0", ".", "pi", "e", "equal"}
};

void initbuttons() {
  Serial.println("Initialazing bus I2C secondary for MCP23017...");

  I2C_Buttons.begin(26, 27, 100000); 
  if (!mcp.begin_I2C(0x27, &I2C_Buttons)) {
    Serial.println("MCP23017 not responding at 0x27");
    PrintLogDisplay("Error MCP23017!");
    while (1); 
  }

  Serial.println("MCP23017 Mounted at adress: 0x27");

  for (int i = 0; i < NUM_ROWS; i++) {
    mcp.pinMode(rowPins[i], INPUT_PULLUP);
  }
  for (int j = 0; j < NUM_COLS; j++) {
    mcp.pinMode(colPins[j], OUTPUT);
    mcp.digitalWrite(colPins[j], HIGH); 
  }
}

void ScanButtons() {
  for (int j = 0; j < NUM_COLS; j++) {
    mcp.digitalWrite(colPins[j], LOW); 
    delayMicroseconds(20);             

    for (int i = 0; i < NUM_ROWS; i++) {
      bool isCurrentlyPressed = (mcp.digitalRead(rowPins[i]) == LOW);

      if (isCurrentlyPressed) {
  
        if (!buttonStates[i][j]) { 
          buttonStates[i][j] = true; 
          
          const char* key = GetShifted() ? keyMap_Shifted[i][j] : keyMap[i][j];
          //const char* shiftedKey = keyMap_Shifted[i][j];
          const char* AiKeys = keyMap_Ai[i][j];
          const char* Keyboard = keyMap_Keyboard[i][j];
          if (GetMenuOption() == "input" &&
              (GetTypeInput() == "ble_chat" || GetTypeInput() == "wifi") && i > 0) {
            const int inputMode = GetInputShiftState();
            if (inputMode == 1) Keyboard = keyMap_KeyboardUpper[i][j];
            else if (inputMode == 2) Keyboard = keyMap_KeyboardNumbers[i][j];
            else if (inputMode == 3) Keyboard = keyMap_KeyboardSymbols[i][j];
          }

          Serial.println("Button Pressed: ");
        if(GetMenuOption() != "ai_expression_assembler"){
          if(GetMenuOption() == "input"){
            ReciveInputMatrix(string(Keyboard));
          }
          else{
            Serial.println(key);
            ReciveInputMatrix(string(key));
            if (GetShifted() && string(key) != "shift") {
              SetShifted(false);
              UnDrawShiftIcon();
            }
          }
        }
        else{
          Serial.println(AiKeys);
          ReciveInputMatrix(string(AiKeys));
        }
        }
      } 
      else {
        buttonStates[i][j] = false;
      }
    }
    mcp.digitalWrite(colPins[j], HIGH); 
  }
}
