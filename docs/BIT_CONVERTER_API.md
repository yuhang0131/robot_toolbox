# BitConverter 类 API 文档

## 概述

`BitConverter` 类提供了与 C# 中 `System.BitConverter` 类相同的功能，用于在基本数据类型和字节数组之间进行转换。这在处理网络通信、文件 I/O、硬件接口等场景时非常有用。

**命名空间**: `robot_toolbox`  
**头文件**: `#include <robot_toolbox/bit_converter.hpp>`

## 主要功能

- ✅ 基本类型 → 字节数组转换
- ✅ 字节数组 → 基本类型转换
- ✅ 十六进制字符串格式化
- ✅ 字节序（大小端）检测和转换
- ✅ 边界检查和异常处理

## 快速示例

```cpp
#include <robot_toolbox/bit_converter.hpp>
using namespace robot_toolbox;

// 1. 基本类型 → 字节数组
int32_t value = 12345;
std::vector<uint8_t> bytes = BitConverter::GetBytes(value);

// 2. 字节数组 → 基本类型
int32_t result = BitConverter::ToInt32(bytes);

// 3. 转换为十六进制字符串
std::string hex = BitConverter::ToString(bytes); // "39-30-00-00"

// 4. 字节序转换
uint32_t reversed = BitConverter::ReverseEndianness(value);
```

---

## API 参考

### 系统信息

#### IsLittleEndian()

检测当前系统的字节序。

```cpp
static bool IsLittleEndian()
```

**返回值**:
- `true`: 小端序（Little Endian，x86/x64）
- `false`: 大端序（Big Endian，网络字节序）

**示例**:
```cpp
if (BitConverter::IsLittleEndian()) {
    std::cout << "系统是小端序" << std::endl;
}
```

---

### 转换为字节数组 (GetBytes)

将基本数据类型转换为字节数组。

#### GetBytes(bool)
```cpp
static std::vector<uint8_t> GetBytes(bool value)
```
返回 1 字节数组，`true` → `{0x01}`，`false` → `{0x00}`

#### GetBytes(int16_t / uint16_t)
```cpp
static std::vector<uint8_t> GetBytes(int16_t value)
static std::vector<uint8_t> GetBytes(uint16_t value)
```
返回 2 字节数组

#### GetBytes(int32_t / uint32_t)
```cpp
static std::vector<uint8_t> GetBytes(int32_t value)
static std::vector<uint8_t> GetBytes(uint32_t value)
```
返回 4 字节数组

#### GetBytes(int64_t / uint64_t)
```cpp
static std::vector<uint8_t> GetBytes(int64_t value)
static std::vector<uint8_t> GetBytes(uint64_t value)
```
返回 8 字节数组

#### GetBytes(float)
```cpp
static std::vector<uint8_t> GetBytes(float value)
```
返回 4 字节数组（IEEE 754 单精度浮点）

#### GetBytes(double)
```cpp
static std::vector<uint8_t> GetBytes(double value)
```
返回 8 字节数组（IEEE 754 双精度浮点）

**示例**:
```cpp
// 整数
int32_t intValue = 0x12345678;
auto bytes = BitConverter::GetBytes(intValue);
// 小端序结果: {0x78, 0x56, 0x34, 0x12}

// 浮点数
float floatValue = 3.14159f;
auto floatBytes = BitConverter::GetBytes(floatValue);
```

---

### 从字节数组转换 (ToXXX)

从字节数组转换回基本数据类型。

#### ToBoolean()
```cpp
static bool ToBoolean(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 bool 值（非零即为 `true`）

#### ToInt16() / ToUInt16()
```cpp
static int16_t ToInt16(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
static uint16_t ToUInt16(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 16 位整数（2 字节）

#### ToInt32() / ToUInt32()
```cpp
static int32_t ToInt32(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
static uint32_t ToUInt32(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 32 位整数（4 字节）

#### ToInt64() / ToUInt64()
```cpp
static int64_t ToInt64(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
static uint64_t ToUInt64(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 64 位整数（8 字节）

#### ToSingle()
```cpp
static float ToSingle(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 float（4 字节）

#### ToDouble()
```cpp
static double ToDouble(const std::vector<uint8_t>& bytes, size_t startIndex = 0)
```
从字节数组读取 double（8 字节）

**参数**:
- `bytes`: 字节数组
- `startIndex`: 起始索引（默认 0）

**异常**:
- `std::out_of_range`: 如果数组边界不足

**示例**:
```cpp
std::vector<uint8_t> bytes = {0x78, 0x56, 0x34, 0x12};
int32_t value = BitConverter::ToInt32(bytes);  // 0x12345678

// 从指定位置读取
std::vector<uint8_t> data = {0x00, 0x01, 0x78, 0x56, 0x34, 0x12};
int32_t value2 = BitConverter::ToInt32(data, 2);  // 从索引 2 开始
```

---

### 字符串转换

#### ToString()
```cpp
static std::string ToString(const std::vector<uint8_t>& bytes, 
                             const std::string& separator = "-")

static std::string ToString(const std::vector<uint8_t>& bytes, 
                             size_t startIndex, 
                             size_t length, 
                             const std::string& separator = "-")
```

将字节数组转换为十六进制字符串。

**参数**:
- `bytes`: 字节数组
- `separator`: 分隔符（默认 `"-"`）
- `startIndex`: 起始索引
- `length`: 长度

**返回值**: 十六进制字符串

**示例**:
```cpp
std::vector<uint8_t> bytes = {0xDE, 0xAD, 0xBE, 0xEF};

std::string hex1 = BitConverter::ToString(bytes);
// 结果: "DE-AD-BE-EF"

std::string hex2 = BitConverter::ToString(bytes, " ");
// 结果: "DE AD BE EF"

std::string hex3 = BitConverter::ToString(bytes, "");
// 结果: "DEADBEEF"

// 部分转换
std::string hex4 = BitConverter::ToString(bytes, 1, 2);
// 结果: "AD-BE"
```

---

### 字节序转换

#### ReverseBytes()
```cpp
static std::vector<uint8_t> ReverseBytes(const std::vector<uint8_t>& bytes)
```
反转字节数组顺序。

**示例**:
```cpp
std::vector<uint8_t> bytes = {0x01, 0x02, 0x03, 0x04};
auto reversed = BitConverter::ReverseBytes(bytes);
// 结果: {0x04, 0x03, 0x02, 0x01}
```

#### ReverseEndianness()
```cpp
static uint16_t ReverseEndianness(uint16_t value)
static uint32_t ReverseEndianness(uint32_t value)
static uint64_t ReverseEndianness(uint64_t value)
```

转换整数的字节序（大端 ↔ 小端）。

**示例**:
```cpp
uint16_t value16 = 0x1234;
uint16_t reversed16 = BitConverter::ReverseEndianness(value16);
// 结果: 0x3412

uint32_t value32 = 0x12345678;
uint32_t reversed32 = BitConverter::ReverseEndianness(value32);
// 结果: 0x78563412

// 实际应用：网络字节序转换
uint32_t hostValue = 0x12345678;
uint32_t networkValue = BitConverter::ReverseEndianness(hostValue);
```

---

## 使用场景

### 1. 网络通信

```cpp
// 发送端：构建数据包
std::vector<uint8_t> packet;

// 添加包头
uint16_t header = 0xAABB;
auto headerBytes = BitConverter::GetBytes(header);
packet.insert(packet.end(), headerBytes.begin(), headerBytes.end());

// 添加数据长度
uint32_t length = 100;
auto lengthBytes = BitConverter::GetBytes(length);
packet.insert(packet.end(), lengthBytes.begin(), lengthBytes.end());

// 添加温度数据
float temperature = 25.5f;
auto tempBytes = BitConverter::GetBytes(temperature);
packet.insert(packet.end(), tempBytes.begin(), tempBytes.end());

// 发送 packet...

// 接收端：解析数据包
size_t offset = 0;
uint16_t receivedHeader = BitConverter::ToUInt16(packet, offset);
offset += sizeof(uint16_t);

uint32_t receivedLength = BitConverter::ToUInt32(packet, offset);
offset += sizeof(uint32_t);

float receivedTemp = BitConverter::ToSingle(packet, offset);
offset += sizeof(float);
```

### 2. 文件 I/O

```cpp
// 写入文件
std::ofstream file("data.bin", std::ios::binary);

int32_t count = 1000;
auto bytes = BitConverter::GetBytes(count);
file.write(reinterpret_cast<char*>(bytes.data()), bytes.size());

// 读取文件
std::ifstream inFile("data.bin", std::ios::binary);
std::vector<uint8_t> buffer(4);
inFile.read(reinterpret_cast<char*>(buffer.data()), 4);
int32_t readCount = BitConverter::ToInt32(buffer);
```

### 3. 硬件接口

```cpp
// 读取传感器数据（假设传感器返回 4 字节浮点数）
std::vector<uint8_t> sensorData = readFromSensor();
float sensorValue = BitConverter::ToSingle(sensorData);

// 发送控制命令
uint32_t command = 0x12345678;
auto commandBytes = BitConverter::GetBytes(command);
writeToDevice(commandBytes);
```

### 4. 调试和日志

```cpp
// 打印二进制数据
std::vector<uint8_t> data = receiveData();
std::cout << "接收到的数据: " 
          << BitConverter::ToString(data, " ") 
          << std::endl;
```

---

## 注意事项

### 1. 字节序

- 默认使用系统字节序（通常是小端序）
- 网络传输时需要注意字节序转换
- 使用 `ReverseEndianness()` 进行转换

```cpp
// 网络字节序通常是大端序
if (BitConverter::IsLittleEndian()) {
    value = BitConverter::ReverseEndianness(value);
}
```

### 2. 边界检查

所有 `ToXXX()` 方法都会检查数组边界：

```cpp
try {
    std::vector<uint8_t> bytes = {0x01, 0x02};
    int32_t value = BitConverter::ToInt32(bytes);  // 需要 4 字节
} catch (const std::out_of_range& e) {
    std::cerr << "数组越界: " << e.what() << std::endl;
}
```

### 3. 浮点数精度

浮点数转换遵循 IEEE 754 标准：
- `float`: 32 位单精度（约 7 位有效数字）
- `double`: 64 位双精度（约 15 位有效数字）

### 4. 性能考虑

- `GetBytes()` 和 `ToXXX()` 使用 `memcpy`，性能高效
- 大量转换时考虑复用字节数组以减少内存分配

---

## 与 C# BitConverter 的差异

| 特性 | C# | C++ (本实现) |
|------|------|-------------|
| 字节数组类型 | `byte[]` | `std::vector<uint8_t>` |
| 异常类型 | `ArgumentException` | `std::out_of_range` |
| 字符串格式 | 默认 "-" | 可自定义分隔符 |
| 字节序检测 | `BitConverter.IsLittleEndian` | `BitConverter::IsLittleEndian()` |
| 静态方法 | ✅ | ✅ |

---

## 完整示例

```cpp
#include <iostream>
#include <robot_toolbox/bit_converter.hpp>

using namespace robot_toolbox;

int main() {
    // 1. 系统信息
    std::cout << "系统字节序: " 
              << (BitConverter::IsLittleEndian() ? "小端" : "大端") 
              << std::endl;
    
    // 2. 基本转换
    int32_t value = 0x12345678;
    auto bytes = BitConverter::GetBytes(value);
    std::cout << "字节: " << BitConverter::ToString(bytes) << std::endl;
    
    int32_t restored = BitConverter::ToInt32(bytes);
    std::cout << "恢复: 0x" << std::hex << restored << std::dec << std::endl;
    
    // 3. 浮点数
    float pi = 3.14159f;
    auto piBytes = BitConverter::GetBytes(pi);
    float restoredPi = BitConverter::ToSingle(piBytes);
    std::cout << "PI: " << restoredPi << std::endl;
    
    // 4. 字节序转换
    uint32_t networkOrder = BitConverter::ReverseEndianness(value);
    std::cout << "网络字节序: 0x" << std::hex << networkOrder << std::endl;
    
    return 0;
}
```

---

## 参考资料

- C# BitConverter 官方文档：https://docs.microsoft.com/en-us/dotnet/api/system.bitconverter
- IEEE 754 浮点数标准：https://en.wikipedia.org/wiki/IEEE_754
- 字节序详解：https://en.wikipedia.org/wiki/Endianness
