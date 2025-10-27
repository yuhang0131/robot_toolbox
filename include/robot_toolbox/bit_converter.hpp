#ifndef ROBOT_TOOLBOX_BIT_CONVERTER_HPP
#define ROBOT_TOOLBOX_BIT_CONVERTER_HPP

#include <vector>
#include <cstdint>
#include <cstring>
#include <string>
#include <algorithm>
#include <stdexcept>

namespace robot_toolbox {

/**
 * @brief BitConverter 类 - 提供基本数据类型与字节数组之间的转换
 * 
 * 功能与 C# 中的 BitConverter 类相同，用于：
 * - 将基本类型转换为字节数组
 * - 从字节数组转换回基本类型
 * - 支持大小端序
 */
class BitConverter {
public:
    /**
     * @brief 获取当前系统的字节序
     * @return true 表示小端序（Little Endian），false 表示大端序（Big Endian）
     */
    static bool IsLittleEndian();

    // ========================================
    // 转换为字节数组 (ToBytes)
    // ========================================

    /**
     * @brief 将 bool 值转换为字节数组
     * @param value bool 值
     * @return 字节向量（长度为 1）
     */
    static std::vector<uint8_t> GetBytes(bool value);

    /**
     * @brief 将 int16_t 转换为字节数组
     * @param value int16_t 值
     * @return 字节向量（长度为 2）
     */
    static std::vector<uint8_t> GetBytes(int16_t value);

    /**
     * @brief 将 uint16_t 转换为字节数组
     * @param value uint16_t 值
     * @return 字节向量（长度为 2）
     */
    static std::vector<uint8_t> GetBytes(uint16_t value);

    /**
     * @brief 将 int32_t 转换为字节数组
     * @param value int32_t 值
     * @return 字节向量（长度为 4）
     */
    static std::vector<uint8_t> GetBytes(int32_t value);

    /**
     * @brief 将 uint32_t 转换为字节数组
     * @param value uint32_t 值
     * @return 字节向量（长度为 4）
     */
    static std::vector<uint8_t> GetBytes(uint32_t value);

    /**
     * @brief 将 int64_t 转换为字节数组
     * @param value int64_t 值
     * @return 字节向量（长度为 8）
     */
    static std::vector<uint8_t> GetBytes(int64_t value);

    /**
     * @brief 将 uint64_t 转换为字节数组
     * @param value uint64_t 值
     * @return 字节向量（长度为 8）
     */
    static std::vector<uint8_t> GetBytes(uint64_t value);

    /**
     * @brief 将 float 转换为字节数组
     * @param value float 值
     * @return 字节向量（长度为 4）
     */
    static std::vector<uint8_t> GetBytes(float value);

    /**
     * @brief 将 double 转换为字节数组
     * @param value double 值
     * @return 字节向量（长度为 8）
     */
    static std::vector<uint8_t> GetBytes(double value);

    // ========================================
    // 从字节数组转换 (FromBytes)
    // ========================================

    /**
     * @brief 从字节数组转换为 bool
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return bool 值
     */
    static bool ToBoolean(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 int16_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return int16_t 值
     */
    static int16_t ToInt16(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 uint16_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return uint16_t 值
     */
    static uint16_t ToUInt16(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 int32_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return int32_t 值
     */
    static int32_t ToInt32(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 uint32_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return uint32_t 值
     */
    static uint32_t ToUInt32(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 int64_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return int64_t 值
     */
    static int64_t ToInt64(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 uint64_t
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return uint64_t 值
     */
    static uint64_t ToUInt64(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 float
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return float 值
     */
    static float ToSingle(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    /**
     * @brief 从字节数组转换为 double
     * @param bytes 字节数组
     * @param startIndex 起始索引（默认 0）
     * @return double 值
     */
    static double ToDouble(const std::vector<uint8_t>& bytes, size_t startIndex = 0);

    // ========================================
    // 字符串转换
    // ========================================

    /**
     * @brief 将字节数组转换为十六进制字符串
     * @param bytes 字节数组
     * @param separator 分隔符（默认 "-"）
     * @return 十六进制字符串，如 "01-FF-A5"
     */
    static std::string ToString(const std::vector<uint8_t>& bytes, const std::string& separator = "-");

    /**
     * @brief 将字节数组的部分内容转换为十六进制字符串
     * @param bytes 字节数组
     * @param startIndex 起始索引
     * @param length 长度
     * @param separator 分隔符（默认 "-"）
     * @return 十六进制字符串
     */
    static std::string ToString(const std::vector<uint8_t>& bytes, size_t startIndex, 
                                 size_t length, const std::string& separator = "-");

    // ========================================
    // 字节序转换
    // ========================================

    /**
     * @brief 反转字节数组（用于字节序转换）
     * @param bytes 字节数组
     * @return 反转后的字节数组
     */
    static std::vector<uint8_t> ReverseBytes(const std::vector<uint8_t>& bytes);

    /**
     * @brief 将 16 位整数从一种字节序转换为另一种
     * @param value 输入值
     * @return 字节序反转后的值
     */
    static uint16_t ReverseEndianness(uint16_t value);

    /**
     * @brief 将 32 位整数从一种字节序转换为另一种
     * @param value 输入值
     * @return 字节序反转后的值
     */
    static uint32_t ReverseEndianness(uint32_t value);

    /**
     * @brief 将 64 位整数从一种字节序转换为另一种
     * @param value 输入值
     * @return 字节序反转后的值
     */
    static uint64_t ReverseEndianness(uint64_t value);

private:
    /**
     * @brief 检查数组边界
     * @param bytes 字节数组
     * @param startIndex 起始索引
     * @param length 需要的长度
     * @throws std::out_of_range 如果越界
     */
    static void CheckBounds(const std::vector<uint8_t>& bytes, size_t startIndex, size_t length);
};

} // namespace robot_toolbox

#endif // ROBOT_TOOLBOX_BIT_CONVERTER_HPP
