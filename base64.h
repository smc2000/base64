#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace base64
{
class Config final {
public:
    constexpr Config() = default;

    explicit Config(std::string const& alphabet);

    char encode(uint8_t sixBits) const;
    int8_t decode(char b64Char) const;

private:
    static constexpr int kAsciiLength = 0x80;
    static constexpr int kBase64AlphabetLength = 64;

    // clang-format off
    std::array<char, kBase64AlphabetLength> m_alphabet = {
        'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
        'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
        '0','1','2','3','4','5','6','7','8','9','+','/'};
    std::array<int8_t, kAsciiLength> m_map = {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63, 52, 53, 54, 55,
        56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1, -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12,
        13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1, -1, 26, 27, 28, 29, 30, 31, 32,
        33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, -1, -1, -1, -1};
    // clang-format on
};

constexpr Config kDefaultConfig;

size_t getEncodedStringLength(size_t const decodedLength);
size_t getDecodedDataLength(std::string_view encodedLength);

[[nodiscard]] std::string encode(char const* data, size_t const length, Config const& config = kDefaultConfig);
[[nodiscard]] std::string encode(uint8_t const* data, size_t const length, Config const& config = kDefaultConfig);

[[nodiscard]] bool decode(std::string_view encoded, std::string& decoded, Config const& config = kDefaultConfig);

[[nodiscard]] bool decode(std::string_view encoded, std::vector<uint8_t>& decoded, Config const& config = kDefaultConfig);
} // namespace base64
