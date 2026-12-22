#include <string>
#include <vector>
#include <TFT_eSPI.h>
#include "touch.h"

#include "bitmap/bitmapimgs.h"

using namespace std;

#ifndef DISPLAY_H
#define DISPLAY_H

void InitDisplay();
void InitDebugDisplay();
void DrawDebugDisplay(string string);
void ClearDebugDisplay();
void PrintLogDisplay(const string& String);
void PrintToDisplayAtLocation(string String, int X_Axis, int Y_Axis, uint16_t ColorString, uint16_t BgColorString, bool bgfill, int Size);
void DrawCenteredText(string Text, int CenterX, int Y, int MaxWidth, uint16_t Color, int Size);
void PrintToDisplayAtLocation_Auto(string String, int X_Axis, int Y_Axis, uint16_t ColorString, uint16_t BgColorString, bool bgfill, int Size, int maxWidth);
void DrawRecangle(int X, int Y, int Size_X, int Size_Y, uint32_t Color);
void ClearDisplay();
void CalculatorModePrint(string String);
void CalculatorModePrintResult(string String);
void CalculatorModeAssembleFunction(string String);
void CalculatorModePrintInteger(int Number);
void CalculatorModeMoveUpText();
void CalculatorModeResetRenderResult();
void ColorPixel(int X, int Y, uint32_t Color);
void drawBmpFromLittleFS(const char *filename, int16_t x, int16_t y);
void DrawBitmap(int PosXImg, int PosYImg, int Size_X_Img, int sizeY_Img, const unsigned char LogoBitmap[]);
void DrawBorderline();
void DrawInputText(string Title, string TypeInput);
void DrawBLEChatWaitingScreen();
void DrawBLEChatScreen(const string& DeviceTitle);
void AddBLEChatMessage(const string& Sender, const string& Message);
void ClearInputArea();
void ClearAIExpression();
void DeleteCharacterExpression();
void UpdateInputText();
void UpdateSelectedWordRight();
void UpdateSelectedWordLeft();
void DeleteInputText();
void UpdateSelectedWordShift();
void DrawShiftIcon();
void UnDrawShiftIcon();
void UpdateInputText_CutomWord(string CustomWord);
string GetTypeInput();
int GetInputShiftState();
void SelectMenu(string Action, string ID);
void DrawMultilineSelection(int BlocksToDraw, int BeginDrawPixel_Rectangle_Y, int BeginDrawPixel_Text_Y, int BeginDrawPixel_Rectangle_X, int BeginDrawPixel_Text_X, int AxisSelectedYPos, vector<string> TextPerBlock);
void DrawCalculatorMenu();
void CalculatorModeDeleteLast();
void DrawLoadingAIRespone();

void DrawErrorScreen(string ErrorText);
void DrawSuccessText(string SuccessText);

void DrawAIExpressionAssembler();

void DrawShiftMenu();
void UnDrawShiftMenu();

void Draw3DGraph();
void Draw3DCube();
void MoveCamera(bool Zoom);
void rotateCube(float deltaX, float deltaY, float deltaZ);

void LoadGraph3DTest();

//HUD
void MountMenuOptions(int PosXImg, int PosYImg, int Size_X_Img, int sizeY_Img, const unsigned char LogoBitmap[], string DescriptionMenu, uint16_t ColorDescription, int XIndexText, string TitleMenu, uint16_t ColorTitleText, bool DrawBackImg, bool DrawFrwdImg);

#endif
