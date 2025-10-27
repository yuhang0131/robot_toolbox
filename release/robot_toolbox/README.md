# Robot Toolbox - 预编译发布包

机器人开发工具箱的预编译版本，包含静态库和头文件，可直接在其他项目中使用。

## 📦 包含内容

```
robot_toolbox/
├── lib/
│   └── librobot_toolbox.a          # 静态库（已合并 libcontrolcan.a）
├── include/
│   ├── robot_toolbox/
│   │   ├── math_utils.h            # 数学工具
│   │   └── zlg_can.hpp             # ZLG CAN 通信
│   └── third_party/
│       └── controlcan.h            # ZLG CAN API 定义
├── README.md                       # 本文件
└── VERSION.txt                     # 版本信息
```

**重要说明**: 
- ✅ `librobot_toolbox.a` 已合并 `libcontrolcan.a`，无需单独链接
- ⚠️  仍需链接系统库：`usb` (libusb-0.1) 和 `pthread`
- 💡 注意是 `libusb-0.1` 而不是 `libusb-1.0`

## 🚀 快速开始

### 1. 复制到项目

```bash
cp -r robot_toolbox /path/to/your/project/libs/
```

### 2. 配置 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.10)
project(YourProject)

set(CMAKE_CXX_STANDARD 14)

# 设置 robot_toolbox 路径
set(ROBOT_TOOLBOX_DIR ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)

# 添加头文件
include_directories(${ROBOT_TOOLBOX_DIR}/include)

# 创建可执行文件
add_executable(your_app main.cpp)

# 链接库 - 只需要一个静态库和两个系统库
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb        # libusb-0.1 (注意不是 usb-1.0)
    pthread
)

# 如果使用 ZLG CAN，需要添加 -no-pie 标志
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
```

### 3. 代码示例

```cpp
#include <iostream>
#include <robot_toolbox/math_utils.h>
#include <robot_toolbox/zlg_can.hpp>

using namespace robot_toolbox;

int main() {
    // 使用数学工具
    double rad = MathUtils::degToRad(90.0);
    double deg = MathUtils::radToDeg(3.14159);
    
    // 使用 ZLG CAN
    ZlgCan can(500, 500);  // 两个通道都使用 500kbps
    can.open();
    
    // ... 你的代码
    
    return 0;
}
```

## 🔧 系统要求

**安装依赖:**
```bash
sudo apt-get install libusb-dev  # libusb-0.1
```

**支持的平台:**
- Linux (Ubuntu 20.04+, Debian 10+)
- GCC 7.0+ 或 Clang 6.0+
- CMake 3.10+

## 📚 API 文档

### MathUtils 类

数学实用工具函数。

**方法：**
- `static double degToRad(double degrees)` - 角度转弧度
- `static double radToDeg(double radians)` - 弧度转角度
- `static double clamp(double value, double min, double max)` - 限制数值范围
- `static double lerp(double a, double b, double t)` - 线性插值

### ZlgCan 类

ZLG CAN 通信接口。

**构造函数：**
- `ZlgCan(int baudrate1, int baudrate2)` - 创建 CAN 对象
  - `baudrate1`: CAN1 波特率 (kbps): 50, 100, 125, 250, 500, 800, 1000
  - `baudrate2`: CAN2 波特率 (kbps): 同上

**方法：**
- `bool open()` - 打开 CAN 设备
- `void close()` - 关闭 CAN 设备
- `bool send(int channel, uint32_t id, const std::vector<uint8_t>& data)` - 发送数据
- `bool receive(int channel, uint32_t& id, std::vector<uint8_t>& data)` - 接收数据

## ❓ 常见问题

### 1. 编译错误：undefined reference to `usb_*`

**原因**: 未链接 libusb 库

**解决**:
```cmake
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb        # 使用 usb 而不是 usb-1.0
    pthread
)
```

### 2. 运行错误：relocation error

**原因**: 使用 ZLG CAN 时需要 -no-pie 标志

**解决**:
```cmake
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
```

### 3. 找不到头文件

**原因**: 未正确添加包含路径

**解决**:
```cmake
include_directories(${ROBOT_TOOLBOX_DIR}/include)
```

## 📄 许可证

详见项目主仓库。

## 🔗 相关链接

- GitHub: https://github.com/yuhang0131/robot_toolbox
- 问题反馈: https://github.com/yuhang0131/robot_toolbox/issues

## 📞 联系方式

如有问题，请在 GitHub 上提交 Issue。

---

**版本**: v1.0.0  
**更新日期**: 2025-10-27
