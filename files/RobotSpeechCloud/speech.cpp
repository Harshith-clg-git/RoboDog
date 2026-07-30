#include "speech.h"

struct CommandEntry {
    const char* word;
    VoiceCommand cmd;
};

// Order matters only if one word could be a substring of another
// (none are, here). Add synonyms freely, e.g. {"go", VoiceCommand::WALK}.
static const CommandEntry kCommands[] = {
    {"walk",  VoiceCommand::WALK},
    {"stop",  VoiceCommand::STOP},
    {"sit",   VoiceCommand::SIT},
    {"stand", VoiceCommand::STAND},
    {"dance", VoiceCommand::DANCE},
    {"sleep", VoiceCommand::SLEEP},
    {"left",  VoiceCommand::LEFT},
    {"right", VoiceCommand::RIGHT},
    {"come",  VoiceCommand::COME},
};
static const int kNumCommands = sizeof(kCommands) / sizeof(kCommands[0]);

VoiceCommand matchCommand(const String& transcript) {
    String lower = transcript;
    lower.toLowerCase();

    for (int i = 0; i < kNumCommands; i++) {
        if (lower.indexOf(kCommands[i].word) != -1) {
            return kCommands[i].cmd;
        }
    }
    return VoiceCommand::NONE;
}

const char* voiceCommandToString(VoiceCommand cmd) {
    switch (cmd) {
        case VoiceCommand::WALK:  return "WALK";
        case VoiceCommand::STOP:  return "STOP";
        case VoiceCommand::SIT:   return "SIT";
        case VoiceCommand::STAND: return "STAND";
        case VoiceCommand::DANCE: return "DANCE";
        case VoiceCommand::SLEEP: return "SLEEP";
        case VoiceCommand::LEFT:  return "LEFT";
        case VoiceCommand::RIGHT: return "RIGHT";
        case VoiceCommand::COME:  return "COME";
        default:                  return "NONE";
    }
}
