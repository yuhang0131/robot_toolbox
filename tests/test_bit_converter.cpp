#include <iostream>
#include <cassert>
#include <cmath>
#include <robot_toolbox/bit_converter.hpp>

using namespace robot_toolbox;

void testGetBytes() {
    std::cout << "测试 GetBytes()..." << std::endl;
    
    // 测试 bool
    auto boolBytes = BitConverter::GetBytes(true);
    assert(boolBytes.size() == 1);
    assert(boolBytes[0] == 1);
    
    // 测试 int16
    auto int16Bytes = BitConverter::GetBytes(static_cast<int16_t>(0x1234));
    assert(int16Bytes.size() == 2);
    
    // 测试 int32
    auto int32Bytes = BitConverter::GetBytes(static_cast<int32_t>(0x12345678));
    assert(int32Bytes.size() == 4);
    
    // 测试 int64
    auto int64Bytes = BitConverter::GetBytes(static_cast<int64_t>(0x123456789ABCDEF0LL));
    assert(int64Bytes.size() == 8);
    
    // 测试 float
    auto floatBytes = BitConverter::GetBytes(3.14159f);
    assert(floatBytes.size() == 4);
    
    // 测试 double
    auto doubleBytes = BitConverter::GetBytes(3.141592653589793);
    assert(doubleBytes.size() == 8);
    
    std::cout << "  ✓ GetBytes() 测试通过" << std::endl;
}

void testToType() {
    std::cout << "测试 ToXXX()..." << std::endl;
    
    // 测试往返转换
    int16_t int16Value = 12345;
    auto bytes = BitConverter::GetBytes(int16Value);
    int16_t result = BitConverter::ToInt16(bytes);
    assert(result == int16Value);
    
    int32_t int32Value = 0x12345678;
    bytes = BitConverter::GetBytes(int32Value);
    int32_t result32 = BitConverter::ToInt32(bytes);
    assert(result32 == int32Value);
    
    float floatValue = 3.14159f;
    bytes = BitConverter::GetBytes(floatValue);
    float resultFloat = BitConverter::ToSingle(bytes);
    assert(std::abs(resultFloat - floatValue) < 0.0001f);
    
    double doubleValue = 3.141592653589793;
    bytes = BitConverter::GetBytes(doubleValue);
    double resultDouble = BitConverter::ToDouble(bytes);
    assert(std::abs(resultDouble - doubleValue) < 0.0000001);
    
    std::cout << "  ✓ ToXXX() 测试通过" << std::endl;
}

void testToString() {
    std::cout << "测试 ToString()..." << std::endl;
    
    std::vector<uint8_t> bytes = {0xDE, 0xAD, 0xBE, 0xEF};
    
    std::string str1 = BitConverter::ToString(bytes);
    assert(str1 == "DE-AD-BE-EF");
    
    std::string str2 = BitConverter::ToString(bytes, " ");
    assert(str2 == "DE AD BE EF");
    
    std::string str3 = BitConverter::ToString(bytes, "");
    assert(str3 == "DEADBEEF");
    
    std::cout << "  ✓ ToString() 测试通过" << std::endl;
}

void testReverseEndianness() {
    std::cout << "测试字节序转换..." << std::endl;
    
    // 测试 16 位
    uint16_t value16 = 0x1234;
    uint16_t reversed16 = BitConverter::ReverseEndianness(value16);
    assert(reversed16 == 0x3412);
    
    // 测试 32 位
    uint32_t value32 = 0x12345678;
    uint32_t reversed32 = BitConverter::ReverseEndianness(value32);
    assert(reversed32 == 0x78563412);
    
    // 测试 64 位
    uint64_t value64 = 0x123456789ABCDEF0ULL;
    uint64_t reversed64 = BitConverter::ReverseEndianness(value64);
    assert(reversed64 == 0xF0DEBC9A78563412ULL);
    
    std::cout << "  ✓ 字节序转换测试通过" << std::endl;
}

void testIndexAccess() {
    std::cout << "测试索引访问..." << std::endl;
    
    std::vector<uint8_t> bytes = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    
    // 测试从不同位置读取
    int16_t value1 = BitConverter::ToInt16(bytes, 0);
    int16_t value2 = BitConverter::ToInt16(bytes, 2);
    assert(value1 != value2);
    
    int32_t value32_1 = BitConverter::ToInt32(bytes, 0);
    int32_t value32_2 = BitConverter::ToInt32(bytes, 4);
    assert(value32_1 != value32_2);
    
    std::cout << "  ✓ 索引访问测试通过" << std::endl;
}

void testBoundaryCheck() {
    std::cout << "测试边界检查..." << std::endl;
    
    std::vector<uint8_t> bytes = {0x01, 0x02, 0x03, 0x04};
    
    bool exceptionThrown = false;
    try {
        // 尝试越界访问
        BitConverter::ToInt32(bytes, 2); // 需要 4 字节，但从索引 2 只有 2 字节
    } catch (const std::out_of_range&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
    
    std::cout << "  ✓ 边界检查测试通过" << std::endl;
}

void testRealWorldScenario() {
    std::cout << "测试实际场景：数据包编解码..." << std::endl;
    
    // 构建数据包
    std::vector<uint8_t> packet;
    
    // 添加包头
    uint16_t header = 0xABCD;
    auto headerBytes = BitConverter::GetBytes(header);
    packet.insert(packet.end(), headerBytes.begin(), headerBytes.end());
    
    // 添加数据长度
    uint32_t length = 12;
    auto lengthBytes = BitConverter::GetBytes(length);
    packet.insert(packet.end(), lengthBytes.begin(), lengthBytes.end());
    
    // 添加传感器数据
    float temperature = 25.5f;
    auto tempBytes = BitConverter::GetBytes(temperature);
    packet.insert(packet.end(), tempBytes.begin(), tempBytes.end());
    
    float humidity = 60.5f;
    auto humBytes = BitConverter::GetBytes(humidity);
    packet.insert(packet.end(), humBytes.begin(), humBytes.end());
    
    // 添加校验和
    uint32_t checksum = 0x12345678;
    auto checksumBytes = BitConverter::GetBytes(checksum);
    packet.insert(packet.end(), checksumBytes.begin(), checksumBytes.end());
    
    // 解析数据包
    size_t offset = 0;
    
    uint16_t parsedHeader = BitConverter::ToUInt16(packet, offset);
    offset += sizeof(uint16_t);
    assert(parsedHeader == header);
    
    uint32_t parsedLength = BitConverter::ToUInt32(packet, offset);
    offset += sizeof(uint32_t);
    assert(parsedLength == length);
    
    float parsedTemp = BitConverter::ToSingle(packet, offset);
    offset += sizeof(float);
    assert(std::abs(parsedTemp - temperature) < 0.0001f);
    
    float parsedHum = BitConverter::ToSingle(packet, offset);
    offset += sizeof(float);
    assert(std::abs(parsedHum - humidity) < 0.0001f);
    
    uint32_t parsedChecksum = BitConverter::ToUInt32(packet, offset);
    offset += sizeof(uint32_t);
    assert(parsedChecksum == checksum);
    
    std::cout << "  ✓ 实际场景测试通过" << std::endl;
}

int main() {
    std::cout << "=== BitConverter 单元测试 ===" << std::endl << std::endl;
    
    try {
        testGetBytes();
        testToType();
        testToString();
        testReverseEndianness();
        testIndexAccess();
        testBoundaryCheck();
        testRealWorldScenario();
        
        std::cout << std::endl;
        std::cout << "✅ 所有测试通过！" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ 测试失败: " << e.what() << std::endl;
        return 1;
    }
}
