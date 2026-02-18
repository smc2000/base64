#include "base64.h"

#include <array>
#include <string>
#include <vector>

namespace
{
constexpr char kBase64PaddingChar = '=';
constexpr int kBase64BlockSize = 4;
constexpr int kBitsPerBase64Char = 6;
constexpr int kBitsPerByte = 8;
constexpr int kByteMask = 0xff;
constexpr int kPlaintextBlockSize = 3;

size_t getPaddingLength(std::string_view str)
{
    size_t paddingLength = 0;
    auto iter = str.crbegin();
    while ((iter != str.crend()) && (*iter == kBase64PaddingChar)) {
        ++paddingLength;
        ++iter;
    }
    return paddingLength;
}

std::string encodeInternal(uint8_t const* data, size_t length, base64::Config const& config)
{
    uint16_t block = 0;
    std::string encoded(base64::getEncodedStringLength(length), kBase64PaddingChar);
    size_t dstIndex = 0, blockIndex = 0;
    for (size_t srcIndex = 0; srcIndex < length; ++srcIndex) {
        ++blockIndex;
        block |= data[srcIndex] & kByteMask;
        encoded[dstIndex] = config.encode((block >> ((kBitsPerByte - kBitsPerBase64Char) * blockIndex)));
        ++dstIndex;
        if (blockIndex == kPlaintextBlockSize) {
            encoded[dstIndex] = config.encode(block);
            ++dstIndex;
            blockIndex = 0;
        }
        block <<= kBitsPerByte;
    }

    if (blockIndex != 0) {
        encoded[dstIndex] = config.encode((block >> ((kBitsPerByte - kBitsPerBase64Char) * (blockIndex + 1))));
    }

    return encoded;
}

bool decodeInternal(std::string_view encoded, uint8_t* data, base64::Config const& config)
{
    size_t const sourceLength = encoded.length() - getPaddingLength(encoded);

    uint16_t block = 0;
    size_t dstIndex = 0, blockIndex = 0;
    constexpr int8_t kInvalidIndex = -1;
    for (size_t srcIndex = 0; srcIndex < sourceLength; ++srcIndex) {
        int8_t const charIndex = config.decode(encoded[srcIndex]);
        if (charIndex == kInvalidIndex) {
            return false;
        }

        block <<= kBitsPerBase64Char;
        block |= charIndex;
        blockIndex %= kBase64BlockSize;
        ++blockIndex;
        if (blockIndex != 1) {
            data[dstIndex] = ((block >> (kBitsPerByte - ((kBitsPerByte - kBitsPerBase64Char) * blockIndex))) & kByteMask);
            ++dstIndex;
        }
    }

    return true;
}
} // namespace

namespace base64
{
/* explicit */ Config::Config(std::string const& alphabet)
{
    if (alphabet.length() != kBase64AlphabetLength) {
        throw std::runtime_error("Base64 alphabet length must be 64 characters");
    }

    m_map.fill(-1);
    std::copy(alphabet.begin(), alphabet.end(), m_alphabet.begin());
    for (auto i = 0u; i < m_alphabet.size(); ++i) {
        m_map[static_cast<size_t>(m_alphabet[i])] = i;
    }
}

char Config::encode(uint8_t sixBits) const
{
    constexpr int kSixBits = 0x3f;
    return m_alphabet[sixBits & kSixBits];
}

int8_t Config::decode(char b64Char) const { return m_map[static_cast<size_t>(b64Char)]; }

size_t getEncodedStringLength(size_t const decodedLength)
{
    return ((decodedLength + kPlaintextBlockSize - 1) / kPlaintextBlockSize) * kBase64BlockSize;
}

size_t getDecodedDataLength(std::string_view encoded)
{
    size_t const actualPaddingLength = getPaddingLength(encoded);

    size_t const lengthWithoutPadding = encoded.length() - actualPaddingLength;
    size_t const sizeOfPartialBlock = lengthWithoutPadding % kBase64BlockSize;
    size_t const expectedPaddingLength = (kBase64BlockSize - sizeOfPartialBlock) % kBase64BlockSize;

    size_t const correctLength = encoded.length() - actualPaddingLength + expectedPaddingLength;
    return (correctLength / kBase64BlockSize) * kPlaintextBlockSize;
}

[[nodiscard]] std::string encode(char const* data, size_t const length, Config const& config /* = kDefaultConfig */)
{
    return encodeInternal(reinterpret_cast<uint8_t const*>(data), length, config);
}

[[nodiscard]] std::string encode(uint8_t const* data, size_t const length, Config const& config /* = kDefaultConfig */)
{
    return encodeInternal(data, length, config);
}

[[nodiscard]] bool decode(std::string_view encoded, std::string& decoded, Config const& config /* = kDefaultConfig */)
{
    size_t const length = getDecodedDataLength(encoded);
    decoded.resize(length);
    auto* data = reinterpret_cast<uint8_t*>(decoded.data());
    return decodeInternal(encoded, data, config);
}

[[nodiscard]] bool decode(std::string_view encoded, std::vector<uint8_t>& decoded, Config const& config /* = kDefaultConfig */)
{
    size_t const length = getDecodedDataLength(encoded);
    decoded.resize(length);
    return decodeInternal(encoded, decoded.data(), config);
}
} // namespace base64
