#ifndef AI_CONFIG_H
#define AI_CONFIG_H

// Copy ai_config.local.h.example to ai_config.local.h for local AI server settings.
// The local file is ignored by Git.
#if __has_include("ai_config.local.h")
#endif

#ifndef AI_ENDPOINT_URL
#define AI_ENDPOINT_URL "" //Fill here with your AI server endpoint URL if you have one, example: http://{ip}/api/v1/chat.
#endif
#ifndef AI_API_KEY
#define AI_API_KEY ""
#endif
#ifndef AI_DEFAULT_MODEL
#define AI_DEFAULT_MODEL "" //Fill here with your AI server model.
#endif
#endif
