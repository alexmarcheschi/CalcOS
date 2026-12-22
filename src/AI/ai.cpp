#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include <cstring>
#include <string>

#include "ai.h"
#include "ai_config.h"
#include "../Display/display.h"
#include "../HUD/menu_sections.h"
#include "../Languages/localizations.h"
#include "../RAM/temp_memory.h"

using namespace std;

static const char* Instructions =
    "You are the AI ​​assistant integrated into CalcOS. Respond in the user's language. "
    "For calculations and mathematical topics, display clear results and steps. "
    "Be concise, do not use emojis. Use ^ for powers, INF for infinity and "
    "=> for arrows. If the request is ambiguous, ask for clarification."
    "Do not use special characters such as è, ù, ~, or ` in your response. ";

static std::string BuildSystemInstructions() {
    return std::string(Instructions) + "\nCURRENT LANGUAGE: " + GetLanguageName();
}

static String ExtractErrorMessage(const String& body) {
    JsonDocument errorDocument;
    DeserializationError error = deserializeJson(errorDocument, body);
    if (!error && errorDocument["error"]["message"].is<const char*>()) {
        return errorDocument["error"]["message"].as<String>();
    }
    return body.substring(0, 160);
}

static void DrawScreenAIResponse(const String& response) {
    ClearDisplay();
    SetMenuOption("ai_response");
    DrawCenteredText(GetDialogString(AI_MENU_TITLE), 160, 8, 280, TFT_PURPLE, 2);
    DrawCenteredText(response.c_str(), 160, 30, 300, TFT_WHITE, 1);
    DrawCenteredText(GetDialogString(DIALOG_PRESS_ENTER_TO_MAINMENU), 160, 224, 300, TFT_YELLOW, 1);
    SetAIFunction("");
}

string MountAIRequest(string prompt) {
    if (WiFi.status() != WL_CONNECTED) {
        String message = GetDialogString(WiFi_NotConnected);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }

    String endpoint = AI_ENDPOINT_URL;
    if (endpoint.length() == 0) {
        String message = GetDialogString(AI_SERVER_URL_NOTSET);
        Serial.println(message);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }
    if (strlen(AI_DEFAULT_MODEL) == 0) {
        String message = GetDialogString(AI_MODEL_NOTSET);
        Serial.println(message);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }
    if (!endpoint.startsWith("http://")) {
        String message = "AI server endpoint must use http:// on the local network";
        Serial.println(message);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }

    Serial.println(GetDialogString(AI_WORKING));
    WiFiClient client;
    HTTPClient http;
    http.setTimeout(60000);
    if (!http.begin(client, endpoint)) {
        String message = "Unable to open AI server endpoint";
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }

    http.addHeader("Content-Type", "application/json");
    if (strlen(AI_API_KEY) > 0) {
        http.addHeader("Authorization", String("Bearer ") + AI_API_KEY);
    }

    JsonDocument request;
    request["model"] = AI_DEFAULT_MODEL;
    request["input"] = prompt.c_str();
    request["system_prompt"] = BuildSystemInstructions();
    request["reasoning"] = "off";

    String requestBody;
    serializeJson(request, requestBody);
    int statusCode = http.POST(requestBody);
    String responseBody = http.getString();
    http.end();

    if (statusCode < 200 || statusCode >= 300) {
        String detail = ExtractErrorMessage(responseBody);
        if(statusCode == 401) {
            detail = GetDialogString(AI_ERROR_RESPONSE_401);
        } else if(statusCode == 404) {
            detail = GetDialogString(AI_ERROR_RESPONSE_404);
        } else if(statusCode == 500) {
            detail = GetDialogString(AI_ERROR_RESPONSE_500);
        }
        else if(statusCode == 503) {
            detail = GetDialogString(AI_ERROR_RESPONSE_503);
        }
        else if(statusCode == -1) {
            detail = GetDialogString(AI_ERROR_RESPONSE_MINUS_ONE);
        }
        String message = "AI Server HTTP " + String(statusCode) + ": " + detail;
        Serial.println(message);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }

    JsonDocument response;
    DeserializationError parseError = deserializeJson(response, responseBody);
    if (parseError) {
        String message = "Invalid AI Server response: " + String(parseError.c_str());
        Serial.println(message);
        DrawScreenAIResponse(message);
        return string(message.c_str());
    }

    String output;
    bool receivedReasoning = false;
    JsonArrayConst outputItems = response["output"].as<JsonArrayConst>();
    for (JsonVariantConst item : outputItems) {
        if (item["type"] == "message" && item["content"].is<const char*>()) {
            if (output.length() > 0) output += "\n";
            output += item["content"].as<String>();
        } else if (item["type"] == "reasoning") {
            receivedReasoning = true;
        }
    }
    if (output.length() == 0) {
        output = receivedReasoning
            ? "AI Server returned reasoning without a final message. Disable reasoning for this model in LM Studio."
            : "AI Server returned an empty response";
    }

    Serial.println(output);
    DrawScreenAIResponse(output);
    return string(output.c_str());
}
