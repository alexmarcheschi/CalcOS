
//TFT_MOSI 23
//TFT_MISO 19
//TFT_SCLK 5
//TFT_CS   22
//TFT_DC   2
//TFT_RST  15

#include <Arduino.h>
#include "display.h"
#include "../ALUOperations/calculator.h"
#include <SPI.h>
#include "../Input/controller.h"
#include "../HUD/menu_sections.h"
#include "../RAM/temp_memory.h"
#include "../Languages/localizations.h"


#define USER_SETUP_LOADED
#include <User_Setup.h>
#include <string>
#include <vector>
#include <TFT_eSPI.h>

#define X_AXIS_MAX_DISPLAY 320
#define Y_AXIS_MAX_DISPLAY 240
#define X_AXIS_HALF_DISPLAY 160
#define Y_AXIS_HALF_DISPLAY 120

//Debug Display
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#define X_AXIS_DEBUG_DISPLAY 128
#define Y_AXIS_DEBUG_DISPLAY 64
#define DEB_SCL_DISPLAY 25
#define DEB_SDA_DISPLAY 33

Adafruit_SSD1306 debDisplay(X_AXIS_DEBUG_DISPLAY, Y_AXIS_DEBUG_DISPLAY, &Wire, -1);

const string AllWordsCaps[26] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z"};
const string AllWordsLower[26] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};
const string AllNumbers[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
const string AllSymbols[32] = {"!", "\"", "#", "$", "%", "&", "'", "(", ")", "*", "+", ",", "-", ".", "/", ":", ";", "<", "=", ">", "?", "@", "[", "\\", "]", "^", "_", "`", "{", "|", "}", "~"};

using namespace std;

TFT_eSPI tft = TFT_eSPI();

const int Text_X_AxisPosition = 10;
int Text_Y_AxisPosition = 0;
const int MaxHoldableWords = 23;

int CurrentWords = 0;
string CurrentInput = "";
int currentXPosition = 7;

const int ExpressionAssemblyPath_Y = 220; // Y Axis where the expression is printed
const int ExpressionAssemblyPath_X = 5; // X Axis where the expression is printed

string CurrentInputText = "";
static int currentIndex = 0;
int Shifted = 0;

static string SelectedInputKey();
static void DrawSelectedInputKey();

vector<string> TextsDisplayed_Log; // LOG
int IndexOperation = 0;

int GetExpressionAssemblyPath(){
    return ExpressionAssemblyPath_Y;
}

void ClearDisplay(){
    tft.fillScreen(TFT_BLACK);
    TextsDisplayed_Log.clear();

    SetCurrentInput("");
    CurrentInputText = "";
    CurrentWords = 0;
    currentXPosition = 7;
}

//INPUT

string Type = "";

string GetTypeInput(){
    return Type;
}

void DrawInputText(string Title, string TypeInput){
    ClearDisplay();
    SetShifted(false);

    SetMenuOption("input");

    Type = TypeInput;
    Shifted = 0;
    currentIndex = 0;
    CurrentInputText = SelectedInputKey();
    tft.fillScreen(0x0);
    tft.drawRect(1, 1, 318, 238, 0xFFFF);
    tft.drawRect(5, 67, 312, 98, 0xFFFF);
    tft.setTextColor(0xFFFF);
    tft.setTextSize(1);
    tft.setTextSize(3);
    DrawCenteredText(CurrentInputText, X_AXIS_HALF_DISPLAY, 207, 80, 0xFFFF, 3);
    tft.setTextColor(0xF206);
    tft.setTextSize(2);
    DrawCenteredText(Title, X_AXIS_HALF_DISPLAY, 38, 280, 0xF206, 2);
    if (TypeInput == "integral") {
        DrawCenteredText(GetDialogString(INTEGRAL_INPUT_HINT), X_AXIS_HALF_DISPLAY, 174, 300, TFT_YELLOW, 1);
    } else if (TypeInput == "integral_indefinite") {
        DrawCenteredText(GetDialogString(INTEGRAL_INDEFINITE_HINT), X_AXIS_HALF_DISPLAY, 174, 300, TFT_YELLOW, 1);
    }
    tft.drawBitmap(191, 209, SmallRightIcon, 12, 20, 0xFFFF);
    tft.drawBitmap(131, 209, SmallLeftIcon, 12, 20, 0xFFFF);


    tft.setTextDatum(TL_DATUM);
}

static string BLEChatPeerTitle;
static vector<string> BLEChatMessages;

static void RenderBLEChatScreen(){
    ClearDisplay();
    SetMenuOption("btle_chat");
    DrawBorderline();
    DrawCenteredText(GetDialogString(BLE_CHAT_TITLE), X_AXIS_HALF_DISPLAY, 5, 290, TFT_CYAN, 1);

    const string deviceLine = string(GetDialogString(BLE_CHAT_PEER)) + ": " + BLEChatPeerTitle;
    DrawCenteredText(deviceLine, X_AXIS_HALF_DISPLAY, 19, 300, TFT_WHITE, 1);
    tft.drawFastHLine(10, 36, 300, TFT_DARKGREY);

    vector<string> chatLines;
    for (size_t i = 0; i < BLEChatMessages.size(); ++i) {
        string remaining = BLEChatMessages[i];
        while (remaining.size() > 48) {
            size_t splitAt = remaining.rfind(' ', 48);
            if (splitAt == string::npos || splitAt == 0) splitAt = 48;
            chatLines.push_back(remaining.substr(0, splitAt));
            remaining.erase(0, splitAt);
            while (!remaining.empty() && remaining[0] == ' ') remaining.erase(0, 1);
        }
        chatLines.push_back(remaining);
    }

    const size_t visibleCount = 7;
    const size_t firstLine = chatLines.size() > visibleCount
        ? chatLines.size() - visibleCount
        : 0;
    int y = 45;
    for (size_t i = firstLine; i < chatLines.size(); ++i) {
        const string& line = chatLines[i];
        tft.setTextSize(1);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.drawString(line.c_str(), 12, y);
        y += 22;
    }

    DrawCenteredText(GetDialogString(BLE_CHAT_PROMPT), X_AXIS_HALF_DISPLAY, 218, 310, TFT_YELLOW, 1);
}

void DrawBLEChatWaitingScreen(){

    BLEChatMessages.clear();
    ClearDisplay();
    SetMenuOption("btle");
    DrawBorderline();
    DrawCenteredText(GetDialogString(BLE_CHAT_TITLE), X_AXIS_HALF_DISPLAY, 5, 290, TFT_CYAN, 1);
    DrawCenteredText(GetDialogString(BLE_CHAT_WAITING), X_AXIS_HALF_DISPLAY, 110, 290, TFT_WHITE, 2);

    // BluetoothParingLogo is a 128x62 monochrome bitmap (992 bytes).
    DrawBitmap((X_AXIS_MAX_DISPLAY - 128) / 2, 42, 128, 62, BluetoothParingLogo);
}

void DrawBLEChatScreen(const string& DeviceTitle){
    if (BLEChatPeerTitle != DeviceTitle) BLEChatMessages.clear();
    BLEChatPeerTitle = DeviceTitle;
    RenderBLEChatScreen();
}

void AddBLEChatMessage(const string& Sender, const string& Message){
    if (Message.empty()) return;
    BLEChatMessages.push_back(Sender + ": " + Message);
    RenderBLEChatScreen();
}

int ExpressionAssemblyAI_X = 13;
int ExpressionAssemblyAI_Y = 125;

void ClearAIExpression(){
    tft.fillRect(54, 125, 265, 9, 0x0);
}


//====3D Stuff ========

float cx = 120;
float cy = 160;


float angleX = 0;
float angleY = 0;
float angleZ = 0;

float camera = 300;

float S = 60;

float vertices[8][3] = {
  {-1, -1, -1},
  { 1, -1, -1},
  { 1,  1, -1},
  {-1,  1, -1},
  {-1, -1,  1},
  { 1, -1,  1},
  { 1,  1,  1},
  {-1,  1,  1}
};


int edges[12][2] = {
  {0,1}, {1,2}, {2,3}, {3,0},
  {4,5}, {5,6}, {6,7}, {7,4},
  {0,4}, {1,5}, {2,6}, {3,7}
};

void rotatePoint(float x, float y, float z,
                 float &rx, float &ry, float &rz) {

  float ax = angleX * DEG_TO_RAD;
  float ay = angleY * DEG_TO_RAD;
  float az = angleZ * DEG_TO_RAD;


  float y1 = y * cos(ax) - z * sin(ax);
  float z1 = y * sin(ax) + z * cos(ax);


  float x2 = x * cos(ay) + z1 * sin(ay);
  float z2 = -x * sin(ay) + z1 * cos(ay);


  float x3 = x2 * cos(az) - y1 * sin(az);
  float y3 = x2 * sin(az) + y1 * cos(az);

  rx = x3;
  ry = y3;
  rz = z2;
}

void project3D(float x, float y, float z,
               int &sx, int &sy) {

  float scale = camera / (camera + z);

  sx = cx + x * scale;
  sy = cy - y * scale;
}

void line3D(float x1, float y1, float z1,
            float x2, float y2, float z2,
            uint16_t color) {

  float rx1, ry1, rz1;
  float rx2, ry2, rz2;

  rotatePoint(x1, y1, z1, rx1, ry1, rz1);
  rotatePoint(x2, y2, z2, rx2, ry2, rz2);

  int sx1, sy1;
  int sx2, sy2;

  project3D(rx1, ry1, rz1, sx1, sy1);
  project3D(rx2, ry2, rz2, sx2, sy2);

  tft.drawLine(sx1, sy1, sx2, sy2, color);
}

void Draw3DGraph() {

    ClearDisplay();


    float ox = 120;
    float oy = 170;

    float L = 90;

  
    line3D(
        0, 0, 0,
        L, 0, 0,
        TFT_RED
    );


    line3D(
        0, 0, 0,
        0, L, 0,
        TFT_GREEN
    );


    line3D(
        0, 0, 0,
        0, 0, L,
        TFT_BLUE
    );


    tft.setTextSize(2);

    tft.setTextColor(TFT_RED);
    tft.drawString("X", 215, 160);

    tft.setTextColor(TFT_GREEN);
    tft.drawString("Y", 125, 55);

    tft.setTextColor(TFT_BLUE);
    tft.drawString("Z", 75, 190);
}

void Draw3DCube() {


    float v[8][3] = {

        {-S, -S, -S},
        { S, -S, -S},
        { S,  S, -S},
        {-S,  S, -S},

        {-S, -S,  S},
        { S, -S,  S},
        { S,  S,  S},
        {-S,  S,  S}
    };


    int px[8];
    int py[8];

    for (int i = 0; i < 8; i++) {

        float x, y, z;

        rotatePoint(
            v[i][0],
            v[i][1],
            v[i][2],
            x, y, z
        );

        project3D(
            x, y, z,
            px[i], py[i]
        );
    }



    tft.drawLine(px[0], py[0], px[1], py[1], TFT_WHITE);
    tft.drawLine(px[1], py[1], px[2], py[2], TFT_WHITE);
    tft.drawLine(px[2], py[2], px[3], py[3], TFT_WHITE);
    tft.drawLine(px[3], py[3], px[0], py[0], TFT_WHITE);


    tft.drawLine(px[4], py[4], px[5], py[5], TFT_WHITE);
    tft.drawLine(px[5], py[5], px[6], py[6], TFT_WHITE);
    tft.drawLine(px[6], py[6], px[7], py[7], TFT_WHITE);
    tft.drawLine(px[7], py[7], px[4], py[4], TFT_WHITE);


    tft.drawLine(px[0], py[0], px[4], py[4], TFT_WHITE);
    tft.drawLine(px[1], py[1], px[5], py[5], TFT_WHITE);
    tft.drawLine(px[2], py[2], px[6], py[6], TFT_WHITE);
    tft.drawLine(px[3], py[3], px[7], py[7], TFT_WHITE);
}

void MoveCamera(bool Zoom){
    //Serial.print("Called camera move function");
    if(Zoom){
        camera++;
        S = S + 5;
    } 
    else{
        camera--;
        S = S - 5;
    }
    Draw3DGraph();
    Draw3DCube();
}

void rotateCube(float deltaX, float deltaY, float deltaZ) {

    angleX += deltaX;
    angleY += deltaY;
    angleZ += deltaZ;

    if (angleX >= 360.0f) angleX -= 360.0f;
    if (angleX < 0.0f)   angleX += 360.0f;
    
    if (angleY >= 360.0f) angleY -= 360.0f;
    if (angleY < 0.0f)   angleY += 360.0f;
    
    if (angleZ >= 360.0f) angleZ -= 360.0f;
    if (angleZ < 0.0f)   angleZ += 360.0f;

    Draw3DGraph();
    Draw3DCube();
}

void LoadGraph3DTest(){
    Draw3DGraph();
    Draw3DCube();

    SetTouchScreenActive(true);
}

// ====== 3D Stuff End ============

void DrawLoadingAIRespone(){
  ClearDisplay();

  SetMenuOption("null");

    tft.drawRect(1, 1, 318, 238, 0xFFFF);
    tft.setTextColor(0xFFFF);
    tft.setTextSize(1);
    DrawCenteredText(GetDialogString(WAITING_AISERVER), X_AXIS_HALF_DISPLAY, 41, 290, TFT_WHITE, 1);
    tft.drawBitmap(124, 90, LoadingIMG, 72, 72, 0xFFFF);

}

void DrawAIExpressionAssembler(){
    ClearDisplay();

    SetMenuOption("ai_expression_assembler");
    tft.fillScreen(0x0);
    tft.drawRect(1, 17, 318, 222, 0xFFFF);

    tft.drawString("f(x) = ", ExpressionAssemblyAI_X, ExpressionAssemblyAI_Y);
}

void DrawCalculatorMenu() {
    ClearDisplay();
    SetShifted(false);
    SetTouchScreenActive(false);

    SetMenuOption("calc");
    tft.fillScreen(0x0);
    tft.drawRect(1, 17, 318, 222, 0xFFFF);

    tft.drawBitmap(5, 2, WarningLogo, 15, 12, 0xFF47);
    tft.drawBitmap(293, 1, BatteryAlimented, 24, 16, 0x8E09);
    tft.drawBitmap(275, 1, NoBLE, 14, 16, 0x3A96);
    if(GetIsConnectedToWifi()) {
        tft.drawBitmap(251, 1, WifiFull, 19, 16, 0x24BE);
    }

    tft.setTextColor(0xFFFF);
    tft.setTextSize(1);
    DrawCenteredText(GetDialogString(CALCULATOR_MENU_TITLE), X_AXIS_HALF_DISPLAY, 5, 190, TFT_WHITE, 1);

    tft.setTextColor(0x63F1);
    tft.drawString("{DEG}", 58, 5);

    tft.setTextColor(0xFC00);
    tft.setTextSize(2);
    //tft.fillRect(5, 217, 8, 15, 0xFFFF);

    CalculatorModeMoveUpText();
    String answer(GetLatestAnswer(), 6);
    while (answer.endsWith("0")) answer.remove(answer.length() - 1);
    if (answer.endsWith(".")) answer.remove(answer.length() - 1);
    if (answer.length() == 0 || answer == "-0") answer = "0";
    CalculatorModePrintResult(answer.c_str());
}

void DrawShiftIcon(){
    tft.drawString("S", 31, 1);
    tft.drawRect(28, 0, 16, 17, 0xFC00);
}

void UnDrawShiftIcon(){
    tft.fillRect(28, 0, 16, 17, 0x0000);
    tft.setTextColor(0x0000);
    tft.drawString("S", 31, 1);
    tft.setTextColor(0xFFFF);
}

int GetInputShiftState(){
    return Shifted;
}

static int InputKeyCount() {
    if (Shifted == 2) return 10;
    if (Shifted == 3) return 32;
    return 26;
}

static string SelectedInputKey() {
    const int count = InputKeyCount();
    if (currentIndex < 0 || currentIndex >= count) currentIndex = 0;
    if (Shifted == 1) return AllWordsCaps[currentIndex];
    if (Shifted == 2) return AllNumbers[currentIndex];
    if (Shifted == 3) return AllSymbols[currentIndex];
    return AllWordsLower[currentIndex];
}

static void DrawSelectedInputKey() {
    CurrentInputText = SelectedInputKey();
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(3);
    DrawCenteredText(CurrentInputText, X_AXIS_HALF_DISPLAY, 207, 80, TFT_WHITE, 3);
}


void UpdateInputText(){
    const string WordToInsert = SelectedInputKey();
    tft.setTextColor(0xFFFF, 0x0000); 
    tft.setTextSize(2);
    
    tft.drawString(WordToInsert.c_str(), currentXPosition, 96);
    
    currentXPosition += tft.textWidth(WordToInsert.c_str(), 2) + 1; 
    
    CurrentWords++;
    SetCurrentInput(GetCurrentInput() + WordToInsert); 

    Serial.print("Current Input: ");
    Serial.println(GetCurrentInput().c_str());
}

void ClearInputArea(){
    tft.fillRect(7, 69, 308, 94, 0x0);
}

void UpdateInputText_CutomWord(string WordToInsert){
    
    ClearInputArea();

    tft.setTextColor(0xFFFF, 0x0000); 
    tft.setTextSize(2);
    
    //tft.drawString(WordToInsert.c_str(), currentXPosition, 96);
    string FullText = (GetCurrentInput() + WordToInsert);

    PrintToDisplayAtLocation_Auto(FullText.c_str(), currentXPosition, 86, 0xFFFF, 0x0000, true, 2, 300);
    
    //currentXPosition += tft.textWidth(WordToInsert.c_str(), 2) + 1; 
    
    CurrentWords++;
    SetCurrentInput(FullText); 

    Serial.print("Current Input: ");
    Serial.println(GetCurrentInput().c_str());
}

void DeleteInputText() {

    string currentInput = GetCurrentInput();

    if (currentInput.empty()) {
        return; 
    }

    currentInput.pop_back();
    SetCurrentInput(currentInput);
    
    if (CurrentWords > 0) {
        CurrentWords--;
    }


    ClearInputArea();

    if (!currentInput.empty()) {

        PrintToDisplayAtLocation_Auto(currentInput, 7, 86, 0xFFFF, 0x0000, true, 2, 310);
    }


    

    size_t lastNewline = currentInput.find_last_of('\n');
    string lastLine = "";
    
    if (lastNewline != string::npos) {
        lastLine = currentInput.substr(lastNewline + 1); 
    } else {
        lastLine = currentInput; 
    }

    
    //currentXPosition = 7 + tft.textWidth(lastLine.c_str(), 2);
}

void UpdateSelectedWordRight(){
    currentIndex = (currentIndex + 1) % InputKeyCount();
    DrawSelectedInputKey();
}

void UpdateSelectedWordShift(){
    Shifted = (Shifted + 1) % 4;
    currentIndex = 0;
    DrawSelectedInputKey();
}

void UpdateSelectedWordLeft(){
    currentIndex = (currentIndex + InputKeyCount() - 1) % InputKeyCount();
    DrawSelectedInputKey();
}

//End Input


//Error/Success Dialog Screen
void DrawErrorScreen(string ErrorText) {
    tft.fillScreen(0x0);
    tft.drawRect(1, 1, 318, 238, 0xFFFF);
    tft.setTextColor(0xFF47);
    tft.setTextSize(2);
    DrawCenteredText(GetDialogString(ERROR_STRING), X_AXIS_HALF_DISPLAY, 34, 280, 0xFF47, 2);
    tft.setTextColor(0xFFFF);
    DrawCenteredText(ErrorText, X_AXIS_HALF_DISPLAY, 81, 280, TFT_WHITE, 1);
    tft.drawBitmap(130, 116, WarningIMG, 64, 64, 0xFFFF);
}

void DrawSuccessText(string SuccessText){
    tft.fillScreen(0x0);
    tft.drawRect(1, 1, 318, 238, 0xFFFF);
    tft.setTextColor(0x8E09);
    tft.setTextSize(2);
    DrawCenteredText(GetDialogString(DONE_STRING), X_AXIS_HALF_DISPLAY, 35, 280, 0x8E09, 2);
    tft.setTextColor(0xFFFF);
    DrawCenteredText(SuccessText, X_AXIS_HALF_DISPLAY, 81, 280, TFT_WHITE, 1);
    tft.drawBitmap(133, 116, DoneIMG, 56, 64, 0x4D6A);
}

void PrintLogDisplay(const string& String){
    AddTextDisplayed(String);

    if(GetTextDisplayedScreen().size() >= (size_t)MaxHoldableWords){
        GetTextDisplayedScreen().erase(GetTextDisplayedScreen().begin());
        Text_Y_AxisPosition = 100;
    }
    else{
        Text_Y_AxisPosition = (Text_Y_AxisPosition + 10);
    }

    DrawCenteredText(String, X_AXIS_HALF_DISPLAY, Text_Y_AxisPosition, 300, TFT_WHITE, 1);
}

void ClearDebugDisplay(){
    debDisplay.clearDisplay();
    debDisplay.display();
}

void DrawDebugDisplay(string string) {
    debDisplay.clearDisplay();      
    debDisplay.setTextSize(1);     
    debDisplay.setTextColor(SSD1306_WHITE); 
    debDisplay.setCursor(0, 0);     
    
    debDisplay.println(string.c_str()); 
    
    debDisplay.display();         
}

void PrintToDisplayAtLocation(string String, int X_Axis, int Y_Axis, uint16_t ColorString, uint16_t BgColorString, bool bgfill, int Size){
    tft.setTextSize(Size);
    tft.setTextColor(ColorString, BgColorString, bgfill);
    tft.drawString(String.c_str(), X_Axis, Y_Axis);
}

void DrawCenteredText(string Text, int CenterX, int Y, int MaxWidth, uint16_t Color, int Size){
    if (MaxWidth <= 0 || Text.empty()) return;

    tft.setTextDatum(TL_DATUM);
    tft.setTextColor(Color, TFT_BLACK);

    int textSize = Size;
    tft.setTextSize(textSize);
    while (textSize > 1 && tft.textWidth(Text.c_str()) > MaxWidth) {
        tft.setTextSize(--textSize);
    }

    const int lineHeight = tft.fontHeight();
    const string space = " ";
    string line;
    int lineY = Y;

    auto drawLine = [&]() {
        if (line.empty()) return;
        const int lineWidth = tft.textWidth(line.c_str());
        tft.drawString(line.c_str(), CenterX - lineWidth / 2, lineY);
        line.clear();
        lineY += lineHeight;
    };

    string word;
    for (size_t i = 0; i <= Text.size(); ++i) {
        const char c = i < Text.size() ? Text[i] : ' ';
        if (c == ' ' || c == '\n' || c == '\r') {
            if (!word.empty()) {
                const string candidate = line.empty() ? word : line + space + word;
                if (!line.empty() && tft.textWidth(candidate.c_str()) > MaxWidth) drawLine();
                line = line.empty() ? word : line + space + word;
                word.clear();
            }
            if (c == '\n' || c == '\r') {
                if (!line.empty()) drawLine();
                else lineY += lineHeight;
                if (c == '\r' && i + 1 < Text.size() && Text[i + 1] == '\n') ++i;
            }
        } else {
            word += c;
        }
    }
    if (!line.empty()) drawLine();
}

void PrintToDisplayAtLocation_Auto(string String, int X_Axis, int Y_Axis, uint16_t ColorString, uint16_t BgColorString, bool bgfill, int Size, int maxWidth) {
    tft.setTextSize(Size);
    tft.setTextColor(ColorString, BgColorString, bgfill);

    int currentX = X_Axis;
    int currentY = Y_Axis;
    int lineHeight = tft.fontHeight(); 
    int rightLimit = X_Axis + maxWidth; 

    std::string word = "";
    std::string space = " ";

    for (size_t i = 0; i < String.length(); i++) {
        char c = String[i];

       
        if (c == '\n' || c == '\r') {
            
            if (!word.empty()) {
                tft.drawString(word.c_str(), currentX, currentY);
                word = "";
            }
      
            currentX = X_Axis;
            currentY += lineHeight;
            
       
            if (c == '\r' && i + 1 < String.length() && String[i + 1] == '\n') {
                i++;
            }
            continue; 
        }

    
        if (c != ' ') {
            word += c; 
        } else {
            if (!word.empty()) {
                int wordWidth = tft.textWidth((word + space).c_str());

                if (currentX + wordWidth > rightLimit) {
                    currentX = X_Axis;        
                    currentY += lineHeight;   
                }

                tft.drawString(word.c_str(), currentX, currentY);
                currentX += tft.textWidth((word + space).c_str());
                word = ""; 
            }
        }
    }


    if (!word.empty()) {
        int wordWidth = tft.textWidth(word.c_str());
        if (currentX + wordWidth > rightLimit) {
            currentX = X_Axis;
            currentY += lineHeight;
        }
        tft.drawString(word.c_str(), currentX, currentY);
    }
}

void ColorPixel(int X, int Y, uint32_t Color){
    tft.drawPixel(X, Y, Color);
}

int IndexSelected = 0;
int MaxIndex = 1;
int AxisSelectedYPos_Global = 52;

void DrawMultilineSelection(int BlocksToDraw, int BeginDrawPixel_Rectangle_Y, int BeginDrawPixel_Text_Y, int BeginDrawPixel_Rectangle_X, int BeginDrawPixel_Text_X, int AxisSelectedYPos, vector<string> TextPerBlock){
    IndexSelected = 0;

    MaxIndex = BlocksToDraw - 1;
    AxisSelectedYPos_Global = AxisSelectedYPos;

    const int SpaceBetweenBlocks = 27;
    for(int i = 0; i < BlocksToDraw; i++){
        BeginDrawPixel_Rectangle_Y = (BeginDrawPixel_Rectangle_Y + SpaceBetweenBlocks);
        BeginDrawPixel_Text_Y = (BeginDrawPixel_Text_Y + SpaceBetweenBlocks);

        DrawRecangle(BeginDrawPixel_Rectangle_X, BeginDrawPixel_Rectangle_Y, 194, 21, 0xFFFF);
        DrawCenteredText(TextPerBlock[i], BeginDrawPixel_Rectangle_X + 97, BeginDrawPixel_Text_Y, 182, TFT_WHITE, 1);
    }
    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos, TFT_WHITE, TFT_BLACK, false, 1);
}

void SelectMenu(string Action, string ID){
        if(Action == "down"){
            Serial.println("Triggered down");
            if (IndexSelected <= (MaxIndex - 1)){
                PrintToDisplayAtLocation(">", 55, AxisSelectedYPos_Global, TFT_BLACK, TFT_BLACK, true, 1);
                AxisSelectedYPos_Global = (AxisSelectedYPos_Global + 27);
                PrintToDisplayAtLocation(">", 55, AxisSelectedYPos_Global, TFT_WHITE, TFT_BLACK, false, 1);
                IndexSelected++;
                }
            }
            else if(Action == "up"){
                Serial.println("Triggered up");
                if(IndexSelected > 0){
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos_Global, TFT_BLACK, TFT_BLACK, true, 1);
                    AxisSelectedYPos_Global = (AxisSelectedYPos_Global - 27);
                    PrintToDisplayAtLocation(">", 55, AxisSelectedYPos_Global, TFT_WHITE, TFT_BLACK, false, 1);
                    IndexSelected--;
                }
            }
            else if(Action == "enter"){
                switch (IndexSelected)
                {
                case 0:
                    MultiBoxDialogInputCases(0, ID);
                    break;
                case 1:
                    MultiBoxDialogInputCases(1, ID);
                    break;
                case 2:
                    MultiBoxDialogInputCases(2, ID);
                    break;
                case 3:
                    MultiBoxDialogInputCases(3, ID);
                    break;
                case 4:
                    MultiBoxDialogInputCases(4, ID);
                    break;
                case 5:
                    MultiBoxDialogInputCases(5, ID);
                    break;
                case 6:
                    MultiBoxDialogInputCases(6, ID);
                    break;
                case 7:
                    MultiBoxDialogInputCases(7, ID);
                    break;

                default:
                    break;
                }
            }
}

//Calculator Mode Begin

void CalculatorModePrint(string String){
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF, 0x0000);
    // A new expression replaces the whole row, including the previous result.
    tft.fillRect(4, 218, 312, 19, TFT_BLACK);
    tft.drawString(String.c_str(), ExpressionAssemblyPath_X, ExpressionAssemblyPath_Y);
}

string AICurrentFunctionString = "";

void CalculatorModeAssembleFunction(string String){
    tft.setTextSize(1);
    tft.setTextColor(0xFFFF, 0x0000);
    AICurrentFunctionString.append(String);
    tft.drawString(AICurrentFunctionString.c_str(), 56, 125);
    SetAIFunction(AICurrentFunctionString);
}

void DeleteCharacterExpression(){
    ClearAIExpression();

    if (!AICurrentFunctionString.empty()) AICurrentFunctionString.pop_back();
    SetAIFunction(AICurrentFunctionString);
    tft.drawString(AICurrentFunctionString.c_str(), 56, 125);
}

void CalculatorModePrintResult(string String){
    tft.setTextSize(2);
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(0xFFFF, 0x0000);
    tft.drawString(String.c_str(), (ExpressionAssemblyPath_X + 290), ExpressionAssemblyPath_Y);
    tft.setTextDatum(TL_DATUM);
}

void CalculatorModeDeleteLast() {
    string currentExpr = GetCurrentExpression();

    if (currentExpr.empty()) {
        return; 
    }
    const string mathFunctions[] = {
        "^2", "sqrt", "sin", "cos", "tan", "tg", "asin", "acos", "atan",
        "log", "ln", "ans", "pi", "e"
    };
    
    bool functionDeleted = false;
    size_t exprLen = currentExpr.length();


    for (const string& func : mathFunctions) {
        size_t funcLen = func.length();
        
        if (exprLen >= funcLen && currentExpr.substr(exprLen - funcLen) == func) {
            currentExpr.erase(exprLen - funcLen);
            functionDeleted = true;
            break;
        }
    }

    if (!functionDeleted) {
        currentExpr.pop_back();
    }

    SetCurrentExpression(currentExpr); 

    // ================================
    //      UPDATE DISPLAY
    // ================================
    
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF, 0x0000);
    tft.fillRect(4, 218, 182, 19, 0x0);
    tft.drawString(currentExpr.c_str(), ExpressionAssemblyPath_X, ExpressionAssemblyPath_Y);
}

void CalculatorModeResetRenderResult(){
    tft.fillRect(186, 218, 132, 19, TFT_BLACK);

}

void CalculatorModePrintInteger(int Number){
    string _TMPValue = to_string(Number);
    tft.drawString(_TMPValue.c_str(), ExpressionAssemblyPath_X, ExpressionAssemblyPath_Y);
}

void CalculatorModeMoveUpText(){
    tft.setTextColor(0xFFFF, 0x0000);
    const vector<string> operations = GetOperationDisplayedScreen();
    const size_t rowsToDraw = operations.size() < 10 ? operations.size() : 10;
    tft.fillRect(4, 18, 182, 198, TFT_BLACK);

    for(size_t i = 0; i < rowsToDraw; i++){
        tft.drawString(operations[i].c_str(), ExpressionAssemblyPath_X, (ExpressionAssemblyPath_Y - 20 - (i*20)));
    }
}

void DrawBorderline(){
    tft.drawRect(2, 1, 318, 238, TFT_WHITE);
}

void DrawRecangle(int X, int Y, int Size_X, int Size_Y, uint32_t Color){
    tft.drawRect(X, Y, Size_X, Size_Y, Color);
}

void DrawBitmap(int PosXImg, int PosYImg, int Size_X_Img, int sizeY_Img, const unsigned char LogoBitmap[]){
    tft.drawBitmap(PosXImg, PosYImg, LogoBitmap, Size_X_Img, sizeY_Img, TFT_WHITE);
}

//=====HUD MOUNTING CODE BEGIN=====

void MountMenuOptions(int PosXImg, int PosYImg, int Size_X_Img, int sizeY_Img, const unsigned char LogoBitmap[], string DescriptionMenu, uint16_t ColorDescription, int XIndexText, string TitleMenu, uint16_t ColorTitleText, bool DrawBackImg, bool DrawFrwdImg){

    ClearDisplay();
    DrawBorderline();
    SetTouchScreenActive(false);
    
    if (LogoBitmap != nullptr) {
        tft.drawBitmap(PosXImg, PosYImg, LogoBitmap, Size_X_Img, sizeY_Img, TFT_WHITE);
    } else {
        const int centerX = PosXImg + Size_X_Img / 2;
        const int centerY = PosYImg + sizeY_Img / 2;
        tft.drawCircle(centerX, centerY, 25, TFT_WHITE);
        tft.drawCircle(centerX, centerY, 9, TFT_WHITE);
        tft.drawLine(centerX, centerY - 36, centerX, centerY - 25, TFT_WHITE);
        tft.drawLine(centerX + 25, centerY, centerX + 36, centerY, TFT_WHITE);
        tft.drawLine(centerX, centerY + 25, centerX, centerY + 36, TFT_WHITE);
        tft.drawLine(centerX - 36, centerY, centerX - 25, centerY, TFT_WHITE);
    }
    tft.setTextColor(ColorTitleText);
    tft.setTextSize(2);
    tft.setFreeFont(NULL);
    DrawCenteredText(TitleMenu, X_AXIS_HALF_DISPLAY, 9, 280, ColorTitleText, 2);
    tft.setTextColor(ColorDescription); 
    DrawCenteredText(DescriptionMenu, X_AXIS_HALF_DISPLAY, 204, 240, ColorDescription, 2);

    SetMenuOption("menu");
    
    if(DrawBackImg){tft.drawBitmap(8, 202, Arrow_Curved_Left, 24, 16, TFT_WHITE);}
    if(DrawFrwdImg){tft.drawBitmap(290, 203, Arrow_Curved_Right, 24, 16, TFT_WHITE);}
}

//=====HUD MOUNTING CODE END=====

void InitDisplay(){
    tft.init();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
}

void InitDebugDisplay(){
    Wire.begin(DEB_SDA_DISPLAY, DEB_SCL_DISPLAY);
    

    if(!debDisplay.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("Error: Debug screen not found"));
    } else {
        debDisplay.clearDisplay();
        debDisplay.display();
    }
}
