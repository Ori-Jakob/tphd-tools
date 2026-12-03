#pragma once

#include <stdint.h>

#include <rplloader/rplloader.h>

namespace App {
namespace GameVersion {
enum Id : uint8_t {
    UNKNOWN = 0,
    V81,   // USA, EUR and JPN share this executable
    V82,   // JPN update; the v81 code with one instruction removed
};

// Reads a few words of the running executable and works out which build it
// is. It also moves every address that goes through TPHD_TEXT() and every
// versioned jump target to match, so it has to run before anything calls into
// the game. Logs what it found when the build is not one the tools know.
Id Detect(const RplHost* host);

Id Current();
const char* Name(Id id);

}
}

// Where the original function behind the fairy revival call lives, for the hook
// stub that jumps to it. 0x02AA6460 on v81, 0x02AA645C on v82.
extern "C" uint32_t g_tphdFairyRevivalTarget;
