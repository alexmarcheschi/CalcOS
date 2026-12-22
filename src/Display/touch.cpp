#include <Arduino.h>

#include "display.h"

#include <SPI.h>
#include <XPT2046_Touchscreen.h>
#include "../Languages/localizations.h"

#define TOUCH_CS   4
#define TOUCH_IRQ  34
#define TOUCH_MOSI 13
#define TOUCH_MISO 12
#define TOUCH_CLK  14

#define TS_MINX 200
#define TS_MAXX 3800
#define TS_MINY 200
#define TS_MAXY 3800

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

int Latest_Y_TouchPoint = 0;
int Latest_X_TouchPoint = 0;

int pixelY = 0;
int pixelX = 0;

bool TouchScreenActive = false;

XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);
SPIClass hspi = SPIClass(HSPI);

void InitTouchScreen(){
    hspi.begin(14, 12, 13, 4);
    ts.begin(hspi);
    ts.setRotation(1);

    PrintLogDisplay(GetDialogString(TouchScreen_Loaded));
}

void CameraScene() {
    if (Latest_Y_TouchPoint > pixelY) {
        //MoveCamera(false);
        rotateCube(-6.0f, -0.0f, 0.0f);

    }
    else if (Latest_Y_TouchPoint < pixelY) {
        //MoveCamera(true);
        rotateCube(6.0f, -0.0f, 0.0f);

    }

    if (Latest_X_TouchPoint > pixelX) {
        rotateCube(-0.0f, -6.0f, 0.0f);

    }
    else if (Latest_X_TouchPoint < pixelX) {
        rotateCube(0.0f, 6.0f, 0.0f);
    }


    Latest_Y_TouchPoint = pixelY;
    Latest_X_TouchPoint = pixelX;
}

void SetTouchScreenActive(bool active) {
    TouchScreenActive = active;
}

bool GetTouchScreenActive() {
    return TouchScreenActive;
}

void LoopTouchScreen(){
  if (!TouchScreenActive) {
            return; // Exit the function if the touchscreen is not active
        }
    if (ts.touched()) {
        TS_Point TouchPoint = ts.getPoint();
        CameraScene();

        pixelX = map(TouchPoint.x, TS_MINX, TS_MAXX, 0, SCREEN_WIDTH);
        pixelY = map(TouchPoint.y, TS_MINY, TS_MAXY, 0, SCREEN_HEIGHT);

        pixelX = constrain(pixelX, 0, SCREEN_WIDTH);
        pixelY = constrain(pixelY, 0, SCREEN_HEIGHT);


        PrintToDisplayAtLocation(".", pixelX, pixelY, 0xfffff, 0xfffff, true, 1);
        Serial.print("X = "); Serial.print(pixelX);
        Serial.print(" | Y = "); Serial.print(pixelY);
        Serial.print(" | Pressure = "); Serial.println(TouchPoint.z);
  }
  //delay(50);
}