#include "s3e/device_id.hpp"

#include "test_macros.hpp"

#include <filesystem>
#include <fstream>
#include <string>

namespace {

bool isValid(const std::string &id) {
    return id.size() == 32 && id.find_first_not_of("0123456789abcdef") == std::string::npos &&
           id != std::string(32, '0');
}

void write(const std::filesystem::path &path, const std::string &content) {
    std::ofstream(path, std::ios::binary) << content;
}

} // namespace

int main() {
    using codboz::loadOrCreateDeviceId;

    const auto directory = std::filesystem::temp_directory_path() / "codboz-device-id-test";
    std::filesystem::remove_all(directory);
    std::filesystem::create_directories(directory);
    const auto path = directory / "device-id";

    const std::string id = loadOrCreateDeviceId(path.string());
    CHECK(isValid(id));
    CHECK(loadOrCreateDeviceId(path.string()) == id);
    CHECK(loadOrCreateDeviceId((directory / "other").string()) != id);
    CHECK(!std::filesystem::exists(directory / "device-id.tmp"));

    for (const std::string &damaged :
         {std::string(), id.substr(1), id + "0", "x" + id.substr(1), std::string(32, '0')}) {
        write(path, damaged);
        const std::string replacement = loadOrCreateDeviceId(path.string());
        CHECK(isValid(replacement));
        CHECK(replacement != damaged);
        CHECK(loadOrCreateDeviceId(path.string()) == replacement);
    }

    const std::string unsaved = (directory / "missing" / "device-id").string();
    CHECK(isValid(loadOrCreateDeviceId(unsaved)));
    CHECK(loadOrCreateDeviceId(unsaved) != loadOrCreateDeviceId(unsaved));

    std::filesystem::remove_all(directory);
    return 0;
}
