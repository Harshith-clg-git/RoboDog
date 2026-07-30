#pragma once
#include <Arduino.h>

// =====================================================================
// speech.h — matches a Deepgram transcript string against your fixed
// vocabulary. This is the ONLY module the rest of the robot (servos,
// OLED, state machine) needs to talk to later.
// =====================================================================

enum class VoiceCommand {
    NONE,
    WALK,
    STOP,
    SIT,
    STAND,
    DANCE,
    SLEEP,
    LEFT,
    RIGHT,
    COME
};

// Matches a free-text transcript (e.g. "walk" or "please walk now")
// against the known command words. Returns VoiceCommand::NONE if no
// known command word appears in the transcript.
VoiceCommand matchCommand(const String& transcript);

const char* voiceCommandToString(VoiceCommand cmd);
