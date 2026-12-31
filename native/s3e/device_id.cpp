#include "device_id.hpp"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>
#include <string_view>
#include <system_error>

namespace codboz {
namespace {

constexpr std::string_view kDigits = "0123456789abcdef";
constexpr std::size_t kDeviceIdLength = 32;

bool isDeviceId(std::string_view value) {
    return value.size() == kDeviceIdLength &&
           value.find_first_not_of(kDigits) == std::string_view::npos &&
           value.find_first_not_of('0') != std::string_view::npos;
}

std::string createDeviceId() {
    std::random_device random;
    std::uniform_int_distribution<std::size_t> digit(0, kDigits.size() - 1);
    std::string id;
    do {
        id.clear();
        std::generate_n(std::back_inserter(id), kDeviceIdLength,
                        [&] { return kDigits[digit(random)]; });
    } while (!isDeviceId(id));
    return id;
}

void save(const std::string &path, const std::string &id) {
    const std::string temporary = path + ".tmp";
    std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
    output << id;
    output.close();
    std::error_code error;
    if (output) {
        std::filesystem::rename(temporary, path, error);
    } else {
        std::filesystem::remove(temporary, error);
    }
}

} // namespace

std::string loadOrCreateDeviceId(const std::string &path) {
    std::ifstream input(path, std::ios::binary);
    std::string id{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    if (!isDeviceId(id)) {
        // If it cannot be saved, a new ID per start is still better than a shared one.
        id = createDeviceId();
        save(path, id);
    }
    return id;
}

} // namespace codboz
