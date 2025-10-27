#include <iostream>
#include <iomanip>
#include <robot_toolbox/bit_converter.hpp>

using namespace robot_toolbox;

void printBytes(const std::vector<uint8_t>& bytes, const std::string& description) {
    std::cout << description << ": ";
    for (uint8_t byte : bytes) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') 
                  << static_cast<int>(byte) << " ";
    }
    std::cout << std::dec << std::endl;
}

int main() {
    std::cout << "=== BitConverter 示例程序 ===" << std::endl << std::endl;

    // 检查系统字节序
    std::cout << "1. 系统字节序检查" << std::endl;
    std::cout << "   系统是" << (BitConverter::IsLittleEndian() ? "小端序" : "大端序") 
              << std::endl << std::endl;

    // 基本类型转字节数组
    std::cout << "2. 基本类型 → 字节数组" << std::endl;
    
    // bool
    bool boolValue = true;
    auto boolBytes = BitConverter::GetBytes(boolValue);
    printBytes(boolBytes, "   bool(true)");

    // int16
    int16_t int16Value = 12345;
    auto int16Bytes = BitConverter::GetBytes(int16Value);
    printBytes(int16Bytes, "   int16(12345)");

    // int32
    int32_t int32Value = 0x12345678;
    auto int32Bytes = BitConverter::GetBytes(int32Value);
    printBytes(int32Bytes, "   int32(0x12345678)");

    // int64
    int64_t int64Value = 0x123456789ABCDEF0LL;
    auto int64Bytes = BitConverter::GetBytes(int64Value);
    printBytes(int64Bytes, "   int64(0x123456789ABCDEF0)");

    // float
    float floatValue = 3.14159f;
    auto floatBytes = BitConverter::GetBytes(floatValue);
    printBytes(floatBytes, "   float(3.14159)");

    // double
    double doubleValue = 3.141592653589793;
    auto doubleBytes = BitConverter::GetBytes(doubleValue);
    printBytes(doubleBytes, "   double(3.141592653589793)");

    std::cout << std::endl;

    // 字节数组转基本类型
    std::cout << "3. 字节数组 → 基本类型" << std::endl;

    // 创建测试字节数组
    std::vector<uint8_t> testBytes = {0x01, 0x39, 0x30, 0x00, 0x78, 0x56, 0x34, 0x12};

    std::cout << "   测试字节数组: ";
    printBytes(testBytes, "");

    bool b = BitConverter::ToBoolean(testBytes, 0);
    std::cout << "   ToBoolean(idx=0): " << std::boolalpha << b << std::endl;

    int16_t i16 = BitConverter::ToInt16(testBytes, 1);
    std::cout << "   ToInt16(idx=1): " << i16 << std::endl;

    int32_t i32 = BitConverter::ToInt32(testBytes, 4);
    std::cout << "   ToInt32(idx=4): 0x" << std::hex << i32 << std::dec << std::endl;

    std::cout << std::endl;

    // 字符串转换
    std::cout << "4. 字节数组 → 十六进制字符串" << std::endl;
    
    std::vector<uint8_t> hexBytes = {0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE};
    std::string hexStr1 = BitConverter::ToString(hexBytes);
    std::string hexStr2 = BitConverter::ToString(hexBytes, " ");
    std::string hexStr3 = BitConverter::ToString(hexBytes, "");

    std::cout << "   字节数组: ";
    printBytes(hexBytes, "");
    std::cout << "   ToString(\"-\"): " << hexStr1 << std::endl;
    std::cout << "   ToString(\" \"): " << hexStr2 << std::endl;
    std::cout << "   ToString(\"\"): " << hexStr3 << std::endl;

    std::cout << std::endl;

    // 字节序转换
    std::cout << "5. 字节序转换" << std::endl;

    uint16_t value16 = 0x1234;
    uint16_t reversed16 = BitConverter::ReverseEndianness(value16);
    std::cout << "   原值(16bit): 0x" << std::hex << value16 
              << " → 反转: 0x" << reversed16 << std::dec << std::endl;

    uint32_t value32 = 0x12345678;
    uint32_t reversed32 = BitConverter::ReverseEndianness(value32);
    std::cout << "   原值(32bit): 0x" << std::hex << value32 
              << " → 反转: 0x" << reversed32 << std::dec << std::endl;

    uint64_t value64 = 0x123456789ABCDEF0ULL;
    uint64_t reversed64 = BitConverter::ReverseEndianness(value64);
    std::cout << "   原值(64bit): 0x" << std::hex << value64 
              << " → 反转: 0x" << reversed64 << std::dec << std::endl;

    std::cout << std::endl;

    // 实际应用场景：网络通信
    std::cout << "6. 实际应用：模拟网络数据包" << std::endl;
    
    // 构建数据包：[包头(2字节)] [长度(4字节)] [数据ID(4字节)] [温度(float)] [压力(double)]
    std::vector<uint8_t> packet;
    
    // 包头
    uint16_t header = 0xAABB;
    auto headerBytes = BitConverter::GetBytes(header);
    packet.insert(packet.end(), headerBytes.begin(), headerBytes.end());
    
    // 数据长度（稍后填充）
    uint32_t dataLength = 16; // 4(ID) + 4(float) + 8(double)
    auto lengthBytes = BitConverter::GetBytes(dataLength);
    packet.insert(packet.end(), lengthBytes.begin(), lengthBytes.end());
    
    // 数据ID
    uint32_t dataId = 12345;
    auto idBytes = BitConverter::GetBytes(dataId);
    packet.insert(packet.end(), idBytes.begin(), idBytes.end());
    
    // 温度（float）
    float temperature = 25.5f;
    auto tempBytes = BitConverter::GetBytes(temperature);
    packet.insert(packet.end(), tempBytes.begin(), tempBytes.end());
    
    // 压力（double）
    double pressure = 101.325;
    auto pressBytes = BitConverter::GetBytes(pressure);
    packet.insert(packet.end(), pressBytes.begin(), pressBytes.end());
    
    std::cout << "   构建的数据包: " << std::endl;
    std::cout << "   " << BitConverter::ToString(packet, " ") << std::endl;
    std::cout << "   数据包大小: " << packet.size() << " 字节" << std::endl;
    
    // 解析数据包
    std::cout << std::endl << "   解析数据包:" << std::endl;
    size_t offset = 0;
    
    uint16_t parsedHeader = BitConverter::ToUInt16(packet, offset);
    offset += sizeof(uint16_t);
    std::cout << "   包头: 0x" << std::hex << parsedHeader << std::dec << std::endl;
    
    uint32_t parsedLength = BitConverter::ToUInt32(packet, offset);
    offset += sizeof(uint32_t);
    std::cout << "   数据长度: " << parsedLength << " 字节" << std::endl;
    
    uint32_t parsedId = BitConverter::ToUInt32(packet, offset);
    offset += sizeof(uint32_t);
    std::cout << "   数据ID: " << parsedId << std::endl;
    
    float parsedTemp = BitConverter::ToSingle(packet, offset);
    offset += sizeof(float);
    std::cout << "   温度: " << parsedTemp << " °C" << std::endl;
    
    double parsedPress = BitConverter::ToDouble(packet, offset);
    offset += sizeof(double);
    std::cout << "   压力: " << parsedPress << " kPa" << std::endl;

    std::cout << std::endl;
    std::cout << "✅ 所有测试完成！" << std::endl;

    return 0;
}
