#ifndef LOCALIZATIONS_H
#define LOCALIZATIONS_H

#include <Arduino.h>

enum Languages { ENG, ITA, NUL };

extern Languages SelectedLanguage;

enum StringID {
    BOOT_DISPLAY_WELCOME,
    BOOT_DISPLAY_DEBUG_WELCOME,
    BOOT_CREATORTAG,
    BOOT_WORKINPROGRESS,
    BOOT_OS_LOADED,
    BOOT_AWAITINGINSTRUCTIONS,
    DIALOG_PRESS_ENTER_TO_MAINMENU,
    AI_WORKING,
    WIFI_MENU_TITLE,
    WIFI_MENU_SCANNING,
    BLE_MENU_TITLE,
    MATH_ENGINE_MENU_TITLE,
    AI_MENU_TITLE,
    WiFi_NotFound,
    Wifi_Connected_At,
    Wifi_Connection_Success,
    Wifi_Connection_Failed,
    Wifi_Connecting_to,
    Wifi_connection_required,
    FUNCTION_MENU_TITLE,
    INTEGRAL_MENU_TITLE,
    EQUATIONS_MENU_TITLE,
    PASSWORD_TEXT,
    WIFI_Press_Enter_to_Disconnect,
    WIFI_Press_Menu_to_Return,
    WiFi_NotConnected,
    WiFi_Connection_Error,
    TouchScreen_Loaded,
    SETTINGS_MENU_TITLE,
    LANGUAGE_SETTINGS_TITLE,
    LANGUAGE_ENGLISH,
    LANGUAGE_ITALIAN,
    CALCULATOR_MENU_TITLE,
    TBD_TEXT,
    ERROR_STRING,
    DONE_STRING,
    WAITING_AISERVER,
    AI_SERVER_SETUP,
    AI_SERVER_NOTSETUP_TITLE,
    AI_SERVER_NOTSETUP_DESC,
    FUNCTION,
    FUNCTION_FULLSTUDY,
    DERIVATE,
    GRAPH,
    BACK_TEXT,
    INTEGRALS,
    INTEGRAL_DEFINED,
    INTEGRAL_UNDEFINED,
    EQUATIONS,
    FREECHAT,
    AI_SERVER_URL_NOTSET,
    AI_MODEL_NOTSET,
    AI_ERROR_RESPONSE_401,
    AI_ERROR_RESPONSE_404,
    AI_ERROR_RESPONSE_500,
    AI_ERROR_RESPONSE_503,
    AI_ERROR_RESPONSE_MINUS_ONE,
    BLE_CHAT_TITLE,
    BLE_CHAT_WAITING,
    BLE_CHAT_INPUT,
    BLE_CHAT_YOU,
    BLE_CHAT_PEER,
    BLE_CHAT_PROMPT,
    INTEGRAL_INPUT_HINT,
    INTEGRAL_INDEFINITE_HINT,
    NUM_STRINGS

};


static const char* const STRINGS[NUM_STRINGS][NUL] = {
    // ENG                       // ITA
    { "==Display Loaded==",      "==Display Caricato==" }, 
    { "DEBUG DISPLAY LOADED!",                "DEBUG DISPLAY CARICATO!"           }, 
    { "Crafted by Alex Marcheschi",       "Creato da Alex Marcheschi" },
    { "!!!WORK IN PROGRESS!!! CODE IS UNFINISHED", "!!!LAVORO IN CORSO!!! CODICE NON FINITO" },
    { "====CALC OS LOADED====",  "====CALC OS CARICATO====" },
    { "Awaiting instructions...", "In attesa di istruzioni..." },
    { "Press 'enter' to return to the main menu", "Premi 'enter' per tornare al menu principale" },
    { "Elaborating request with AI...", "Elaborazione richiesta con AI..." },
    { "Wi-Fi", "Wi-Fi" },
    { "Scanning for available networks...", "Scansione delle reti disponibili..." },
    { "Bluetooth Low Energy", "Bluetooth Low Energy" },
    { "Math Engine", "Engine Matematico" },
    { "AI", "AI" },
    {"Wi-Fi not found", "Wi-Fi non trovato" },
    {"Connected to: ", "Connesso a: "},
    {"Connection successful!", "Connessione Effettuata!"},
    {"Connection failed!", "Impossibile Connettersi"},
    {"Connecting to: ", "Connessione a: "},
    {"Internet connection required!", "Connessione a internet Richiesta!"},
    {"Functions", "Funzioni"},
    {"Integrals", "Integrali"},
    {"Equations", "Equazioni"},
    {"Password", "Password"},
    {"Press 'enter' to disconnect", "Premi 'enter' per disconnetterti"},
    {"Press 'menu' to return to the main menu", "Premi 'menu' per tornare al menu principale"},
    {"Wi-Fi not connected", "Wi-Fi non connesso"},
    {"Wi-Fi connection error", "Errore di connessione Wi-Fi"},
    {"Touch screen loaded", "Touch screen caricato"},
    {"Settings", "Impostazioni"},
    {"Language", "Lingua"},
    {"English", "Inglese"},
    {"Italian", "Italiano"},
    {"Calculator", "Calcolatrice"},
    {"This feature is not yet implemented. (TBD)", "Questa funzione non e ancora disponibile."},
    {"Error", "Errore"},
    {"Done", "Fatto"},
    {"Waiting response from server...", "Attendo la risposta dal server..."},
    {"AI server", "Server AI"},
    {"AI server is not setup!", "Il server AI non e configurato!"},
    {"Please set it up in Settings > AI Server", "Configuralo in Impostazioni > Server AI"},
    {"Function", "Funzione"},
    {"Full study", "Studio completo"},
    {"Derivative", "Derivata"},
    {"Graph", "Grafico"},
    {"Back", "Indietro"},
    {"Integrals", "Integrali"},
    {"Definite integral", "Integrale definito"},
    {"Indefinite integral", "Integrale indefinito"},
    {"Equations", "Equazioni"},
    {"Free chat", "Chat libera"},
    {"Please set the AI server URL in ai_config.local.h", "Imposta l'URL del server AI in ai_config.local.h"},
    {"Please set AI_DEFAULT_MODEL to a model ID", "Imposta AI_DEFAULT_MODEL con l'ID di un modello"},
    {"Unauthorized. Check your AI API key.", "Non autorizzato. Controlla la tua chiave API AI."},
    {"Not Found. Check the AI server endpoint URL.", "Non trovato. Controlla l'URL del server AI."},
    {"Internal Server Error. The AI server encountered an error.", "Errore interno del server. Il server AI ha riscontrato un errore."},
    {"Service Unavailable. The AI server is currently unavailable.", "Servizio non disponibile. Il server AI non e attualmente disponibile."},
    {"Connection failed. Check your network connection and the AI server health.", "Connessione fallita. Controlla la tua connessione di rete e lo stato del server AI."},
    {"Bluetooth chat", "Chat Bluetooth"},
    {"Waiting for a device...", "In attesa di un dispositivo..."},
    {"Message", "Messaggio"},
    {"You", "Tu"},
    {"Device", "Dispositivo"},
    {"ENTER: write/send   MENU: exit", "INVIO: scrivi/invia   MENU: esci"},
    {"UP: calculate integral", "SU: calcola l'integrale"},
    {"UP: ask AI for antiderivative", "SU: chiedi all'AI la primitiva"}
};


inline void SetLanguage(Languages newLang) {
    if (newLang >= 0 && newLang < NUL) {
        SelectedLanguage = newLang;
    }
}

inline const char* GetDialogString(StringID id) {
    if (id < 0 || id >= NUM_STRINGS) {
        return ""; // Return an empty string for invalid IDs
    }

    int langIndex = static_cast<int>(SelectedLanguage);
    if (langIndex < 0 || langIndex >= NUL) {
        langIndex = static_cast<int>(ENG); //Fallback Lang
    }

    return STRINGS[id][langIndex];
}

static const char* GetLanguageName()
{
    switch (SelectedLanguage)
    {
        case ENG: return "ENG";
        case ITA: return "ITA";
        case NUL: return "NUL";
        default:  return "ENG";
    }
}
#endif
