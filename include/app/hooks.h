#pragma once

#include <stdint.h>

#include <rplloader/rplloader.h>

namespace App {
extern const RplHook  gHooks[];
extern const uint32_t gHookCount;

// Applies the required cCt_Counter hook at the address of the running game
// version. GameVersion::Detect() has to have run first.
bool InstallFrameHook(const RplHost* host);

bool RegisterDynamicHooks(const RplHost* host);
}
