# ZLG CAN 库集成说明

## 概述

本项目已成功集成 ZLG CAN 控制库（`libcontrolcan.a`），用于周立功CAN卡的通信。

## 目录结构

```
robot_toolbox/
├── include/robot_toolbox/
│   └── zlg_can.hpp          # ZLG CAN 类头文件
├── src/
│   └── zlg_can.cpp          # ZLG CAN 类实现
├── third_party/
│   ├── include/
│   │   └── controlcan.h     # ZLG CAN 库头文件
│   └── lib/
│       └── libcontrolcan.a  # ZLG CAN 静态库
└── examples/
    └── zlg_can_example.cpp  # 使用示例
```

## 依赖项

### 系统依赖
- **libusb-dev**: USB 通信库（必需）
  ```bash
  sudo apt install libusb-dev
  ```

## CMake 配置说明

### 1. 第三方库路径配置
```cmake
# 包含第三方头文件目录
include_directories(${PROJECT_SOURCE_DIR}/third_party/include)

# 查找 libcontrolcan.a
find_library(CONTROLCAN_LIB 
    NAMES controlcan libcontrolcan
    PATHS ${PROJECT_SOURCE_DIR}/third_party/lib
    NO_DEFAULT_PATH
)
```

### 2. 链接库配置
```cmake
# 静态库链接（本项目仅生成静态库）
target_link_libraries(${PROJECT_NAME} PUBLIC 
    ${CONTROLCAN_LIB}  # ZLG CAN 库
    ${USB_LIB}         # libusb 库
    pthread            # 线程库
)
```

### 3. 重要注意事项

#### 关于静态库
由于 `libcontrolcan.a` 没有使用 `-fPIC` 编译，本项目**仅生成静态库**。
- ✅ **静态库** (`librobot_toolbox.a`) 包含完整的 ZLG CAN 功能
- ❌ **不再生成动态库**

#### 关于 PIE (Position Independent Executable)
使用 ZLG CAN 的可执行文件需要禁用 PIE：
```cmake
set_target_properties(your_executable PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

## 使用示例

### 基本用法
```cpp
#include "robot_toolbox/zlg_can.hpp"

int main() {
    // 创建 ZlgCan 对象，设置两个通道的波特率为 500kbps
    robot_toolbox::ZlgCan can(500, 500);
    
    // 发送数据到 CAN1
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
    int ret = can.can1_send(0x123, data);
    
    // 从 CAN1 接收数据
    std::vector<uint8_t> recv_data;
    if (can.can1_receive(0x123, recv_data)) {
        // 处理接收到的数据
    }
    
    return 0;
}
```

### 编译示例程序
```bash
cd /home/yuhang/Code/robot_toolbox
./build.sh

# 运行示例
./build/bin/zlg_can_example
```

## 在其他项目中使用

### 方法 1: 链接静态库（推荐）
```cmake
# 查找 robot_toolbox 库
find_library(ROBOT_TOOLBOX_LIB 
    NAMES robot_toolbox
    PATHS /path/to/robot_toolbox/build/lib
)

# 包含头文件
include_directories(/path/to/robot_toolbox/include)
include_directories(/path/to/robot_toolbox/third_party/include)

# 链接库
add_executable(your_program main.cpp)
target_link_libraries(your_program 
    ${ROBOT_TOOLBOX_LIB}
    usb
    pthread
)

# 禁用 PIE（如果使用 ZLG CAN 功能）
set_target_properties(your_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

### 方法 2: 直接编译链接
```bash
g++ your_program.cpp \
    -I/path/to/robot_toolbox/include \
    -I/path/to/robot_toolbox/third_party/include \
    -L/path/to/robot_toolbox/build/lib \
    -lrobot_toolbox \
    -lusb \
    -lpthread \
    -no-pie \
    -o your_program
```

## 故障排查

### 编译错误: undefined reference to `usb_*`
**原因**: 缺少 libusb 库

**解决方案**:
```bash
sudo apt install libusb-dev
```

### 编译错误: relocation R_X86_64_32S ... can not be used when making a PIE object
**原因**: 程序默认启用了 PIE，但 libcontrolcan.a 不支持

**解决方案**: 在 CMakeLists.txt 中禁用 PIE
```cmake
set_target_properties(your_target PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

### 编译错误: can not be used when making a shared object
**原因**: libcontrolcan.a 没有使用 -fPIC 编译，无法链接到动态库

**解决方案**: 使用静态库版本 (`librobot_toolbox.a`)

### 运行时错误: Cannot find USB device
**原因**: 
1. CAN 设备未连接
2. USB 权限不足

**解决方案**:
```bash
# 检查设备
lsusb

# 添加 USB 设备权限（临时）
sudo chmod 666 /dev/bus/usb/*/*

# 或添加 udev 规则（永久）
sudo nano /etc/udev/rules.d/99-zlgcan.rules
# 添加: SUBSYSTEM=="usb", ATTR{idVendor}=="YOUR_VENDOR_ID", MODE="0666"
sudo udevadm control --reload-rules
```

## API 参考

### ZlgCan 类

#### 构造函数
```cpp
ZlgCan(int baudrate1, int baudrate2);
```
- `baudrate1`: CAN1 通道波特率 (kbps)
- `baudrate2`: CAN2 通道波特率 (kbps)
- 支持的波特率: 10, 20, 40, 50, 80, 100, 125, 200, 250, 400, 500, 666, 800, 1000

#### 发送数据
```cpp
int can1_send(uint32_t can_id, const std::vector<uint8_t> &data);
int can2_send(uint32_t can_id, const std::vector<uint8_t> &data);
```
- `can_id`: CAN 帧 ID
- `data`: 要发送的数据（最多 8 字节）
- 返回值: 0 表示成功，其他值表示失败

#### 接收数据
```cpp
bool can1_receive(uint32_t can_id, std::vector<uint8_t> &value) const;
bool can2_receive(uint32_t can_id, std::vector<uint8_t> &value) const;
```
- `can_id`: 要接收的 CAN 帧 ID
- `value`: 接收到的数据
- 返回值: true 表示成功接收，false 表示未接收到数据

## 版本信息

- **libcontrolcan**: 周立功提供的静态库
- **robot_toolbox**: v1.0.0
- **编译器要求**: GCC 5.0+ (C++14)
- **系统要求**: Linux (Ubuntu 18.04+)

## 许可证

请遵守 ZLG CAN 库的许可证条款。
