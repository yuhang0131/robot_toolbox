#include <robot_toolbox/bit_converter.hpp>
#include <cstdio>

namespace robot_toolbox {

// ========================================
// 系统信息
// ========================================

bool BitConverter::IsLittleEndian() {
    uint16_t value = 0x0001;
    uint8_t* ptr = reinterpret_cast<uint8_t*>(&value);
    return ptr[0] == 0x01;
}

// ========================================
// 转换为字节数组 (GetBytes)
// ========================================

std::vector<uint8_t> BitConverter::GetBytes(bool value) {
    return std::vector<uint8_t>{static_cast<uint8_t>(value ? 1 : 0)};
}

std::vector<uint8_t> BitConverter::GetBytes(int16_t value) {
    std::vector<uint8_t> bytes(sizeof(int16_t));
    std::memcpy(bytes.data(), &value, sizeof(int16_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(uint16_t value) {
    std::vector<uint8_t> bytes(sizeof(uint16_t));
    std::memcpy(bytes.data(), &value, sizeof(uint16_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(int32_t value) {
    std::vector<uint8_t> bytes(sizeof(int32_t));
    std::memcpy(bytes.data(), &value, sizeof(int32_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(uint32_t value) {
    std::vector<uint8_t> bytes(sizeof(uint32_t));
    std::memcpy(bytes.data(), &value, sizeof(uint32_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(int64_t value) {
    std::vector<uint8_t> bytes(sizeof(int64_t));
    std::memcpy(bytes.data(), &value, sizeof(int64_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(uint64_t value) {
    std::vector<uint8_t> bytes(sizeof(uint64_t));
    std::memcpy(bytes.data(), &value, sizeof(uint64_t));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(float value) {
    std::vector<uint8_t> bytes(sizeof(float));
    std::memcpy(bytes.data(), &value, sizeof(float));
    return bytes;
}

std::vector<uint8_t> BitConverter::GetBytes(double value) {
    std::vector<uint8_t> bytes(sizeof(double));
    std::memcpy(bytes.data(), &value, sizeof(double));
    return bytes;
}

// ========================================
// 从字节数组转换 (FromBytes)
// ========================================

bool BitConverter::ToBoolean(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, 1);
    return bytes[startIndex] != 0;
}

int16_t BitConverter::ToInt16(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(int16_t));
    int16_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(int16_t));
    return value;
}

uint16_t BitConverter::ToUInt16(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(uint16_t));
    uint16_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(uint16_t));
    return value;
}

int32_t BitConverter::ToInt32(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(int32_t));
    int32_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(int32_t));
    return value;
}

uint32_t BitConverter::ToUInt32(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(uint32_t));
    uint32_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(uint32_t));
    return value;
}

int64_t BitConverter::ToInt64(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(int64_t));
    int64_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(int64_t));
    return value;
}

uint64_t BitConverter::ToUInt64(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(uint64_t));
    uint64_t value;
    std::memcpy(&value, &bytes[startIndex], sizeof(uint64_t));
    return value;
}

float BitConverter::ToSingle(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(float));
    float value;
    std::memcpy(&value, &bytes[startIndex], sizeof(float));
    return value;
}

double BitConverter::ToDouble(const std::vector<uint8_t>& bytes, size_t startIndex) {
    CheckBounds(bytes, startIndex, sizeof(double));
    double value;
    std::memcpy(&value, &bytes[startIndex], sizeof(double));
    return value;
}

// ========================================
// 字符串转换
// ========================================

std::string BitConverter::ToString(const std::vector<uint8_t>& bytes, const std::string& separator) {
    if (bytes.empty()) {
        return "";
    }

    std::string result;
    result.reserve(bytes.size() * 3);

    for (size_t i = 0; i < bytes.size(); ++i) {
        if (i > 0) {
            result += separator;
        }
        char buf[3];
        snprintf(buf, sizeof(buf), "%02X", bytes[i]);
        result += buf;
    }

    return result;
}

std::string BitConverter::ToString(const std::vector<uint8_t>& bytes, size_t startIndex, 
                                   size_t length, const std::string& separator) {
    CheckBounds(bytes, startIndex, length);
    std::vector<uint8_t> subBytes(bytes.begin() + startIndex, 
                                  bytes.begin() + startIndex + length);
    return ToString(subBytes, separator);
}

// ========================================
// 字节序转换
// ========================================

std::vector<uint8_t> BitConverter::ReverseBytes(const std::vector<uint8_t>& bytes) {
    std::vector<uint8_t> reversed = bytes;
    std::reverse(reversed.begin(), reversed.end());
    return reversed;
}

uint16_t BitConverter::ReverseEndianness(uint16_t value) {
    return ((value & 0xFF00) >> 8) | ((value & 0x00FF) << 8);
}

uint32_t BitConverter::ReverseEndianness(uint32_t value) {
    return ((value & 0xFF000000) >> 24) |
           ((value & 0x00FF0000) >> 8)  |
           ((value & 0x0000FF00) << 8)  |
           ((value & 0x000000FF) << 24);
}

uint64_t BitConverter::ReverseEndianness(uint64_t value) {
    return ((value & 0xFF00000000000000ULL) >> 56) |
           ((value & 0x00FF000000000000ULL) >> 40) |
           ((value & 0x0000FF0000000000ULL) >> 24) |
           ((value & 0x000000FF00000000ULL) >> 8)  |
           ((value & 0x00000000FF000000ULL) << 8)  |
           ((value & 0x0000000000FF0000ULL) << 24) |
           ((value & 0x000000000000FF00ULL) << 40) |
           ((value & 0x00000000000000FFULL) << 56);
}

// ========================================
// 私有方法
// ========================================

void BitConverter::CheckBounds(const std::vector<uint8_t>& bytes, size_t startIndex, size_t length) {
    if (startIndex + length > bytes.size()) {
        throw std::out_of_range("Byte array index out of range");
    }
}

} // namespace robot_toolbox
