#pragma once

#include <string>

namespace codboz {

// The device ID that the game sends when it logs in online. The server keeps one account per ID, so
// each installation needs its own. Creates a random ID the first time and keeps it in the file.
std::string loadOrCreateDeviceId(const std::string &path);

} // namespace codboz
