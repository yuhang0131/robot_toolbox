# robot_toolbox

机器人开发过程中可能用到的工具箱。

## 🚀 快速开始（开发者）

### 一键编译发布

```bash
# 完整编译（首次或清理后）
./build_and_release.sh clean

# 增量编译
./build_and_release.sh
```

编译完成后，发布包位于 `release/robot_toolbox/`，包含：
- ✅ 单一静态库（已合并所有依赖）
- ✅ 完整头文件
- ✅ 使用文档和示例

**详细指南**: 
- 📘 使用说明：[`QUICK_START.md`](QUICK_START.md)
- 📘 部署文档：[`DEPLOYMENT.md`](DEPLOYMENT.md)
- 📘 发布包文档：[`release/robot_toolbox/README.md`](release/robot_toolbox/README.md)

## 📦 功能模块

### 1. 数学工具 (MathUtils)
- 角度弧度转换
- 数值限制和插值
- 向量运算

### 2. 位转换器 (BitConverter)
- 基本类型与字节数组互转
- 十六进制字符串格式化
- 字节序检测和转换
- 与 C# BitConverter 功能相同

### 3. 运动学 (Kinematics)
- 正运动学计算
- 逆运动学计算
- DH 参数配置

### 4. 轨迹规划 (Trajectory)
- 五次多项式轨迹
- 梯形速度曲线
- S 型曲线规划

### 5. ZLG CAN 通信 (ZlgCan)
- 周立功 CAN 卡通信
- 双通道支持
- 可配置波特率

## 🚀 快速开始（使用者）

如果你只想使用预编译的库，无需编译源码：

```bash
# 复制发布包到你的项目
cp -r release/robot_toolbox /path/to/your/project/libs/

# 在 CMakeLists.txt 中配置
set(ROBOT_TOOLBOX_DIR ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)
include_directories(${ROBOT_TOOLBOX_DIR}/include)
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb pthread
)
```

详见 [`release/robot_toolbox/README.md`](release/robot_toolbox/README.md)

---

## 🔧 开发指南

### 依赖安装
```bash
# Ubuntu/Debian
sudo apt install build-essential cmake libusb-dev
```

### 编译项目
```bash
git clone https://github.com/yuhang0131/robot_toolbox.git
cd robot_toolbox
./build.sh
```

### 生成的文件
- **静态库**: `build/lib/librobot_toolbox.a`
- **示例程序**: `build/bin/*_example`

> **注意**: 由于 ZLG CAN 库限制，本项目仅生成静态库版本。

## 📖 使用示例

### 数学工具
```cpp
#include "robot_toolbox/math_utils.h"

double rad = robot_toolbox::MathUtils::degToRad(90.0);
double clamped = robot_toolbox::MathUtils::clamp(value, 0.0, 10.0);
```

### ZLG CAN 通信
```cpp
#include "robot_toolbox/zlg_can.hpp"

robot_toolbox::ZlgCan can(500, 500);  // 500kbps
std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
can.can1_send(0x123, data);
```

详细文档请参考：
- [如何使用本库](docs/HOW_TO_USE.md) ⭐ **推荐先看这个**
- [ZLG CAN 集成说明](docs/ZLG_CAN_INTEGRATION.md)
- [API 文档](docs/API.md)

## 🔧 在其他项目中使用

### CMake 项目
```cmake
include_directories(/path/to/robot_toolbox/include)
find_library(ROBOT_TOOLBOX robot_toolbox PATHS /path/to/robot_toolbox/build/lib)
target_link_libraries(your_target ${ROBOT_TOOLBOX} usb pthread)
```

### 直接编译
```bash
g++ your_code.cpp \
    -I/path/to/robot_toolbox/include \
    -L/path/to/robot_toolbox/build/lib \
    -lrobot_toolbox -lusb -lpthread \
    -o your_program
```

## 📁 项目结构

```
robot_toolbox/
├── include/robot_toolbox/    # 公共头文件
├── src/                      # 源代码实现
├── third_party/              # 第三方库
│   ├── include/              # 第三方头文件
│   └── lib/                  # 第三方库文件
├── examples/                 # 示例程序
├── tests/                    # 单元测试
├── docs/                     # 文档
├── .vscode/                  # VS Code 配置
└── CMakeLists.txt           # CMake 配置
```

## 🛠️ VS Code 开发

项目已配置 VS Code 支持：
- 代码补全和跳转
- 一键编译和调试
- CMake 集成

详情查看 [.vscode/QUICK_START.md](.vscode/QUICK_START.md)

## ⚠️ 注意事项

### ZLG CAN 使用限制
- 仅静态库 (`librobot_toolbox.a`) 包含 ZLG CAN 功能
- 使用 ZLG CAN 的程序需要禁用 PIE（在 CMakeLists.txt 中配置）
- 需要 root 权限或正确配置 USB 设备权限

### 构建选项
```bash
# 仅构建库（不构建示例和测试）
cmake -DBUILD_EXAMPLES=OFF -DBUILD_TESTS=OFF ..

# Release 模式
cmake -DCMAKE_BUILD_TYPE=Release ..
```

## 📝 许可证

本项目采用 [LICENSE](LICENSE) 中的许可证。

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📮 联系方式

- GitHub: [@yuhang0131](https://github.com/yuhang0131)
