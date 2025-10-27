#!/bin/bash
# 自动生成 robot_toolbox 发布包
# 使用方法: ./make_release.sh

set -e  # 遇到错误立即退出

echo "=========================================="
echo "  robot_toolbox 发布包生成脚本"
echo "=========================================="
echo ""

# 检查是否已编译
if [ ! -f "build/lib/librobot_toolbox.a" ]; then
    echo "❌ 错误: 找不到编译好的库文件"
    echo "请先编译项目:"
    echo "  mkdir -p build && cd build"
    echo "  cmake .. && make"
    echo "  cd .."
    exit 1
fi

# 版本号（可以修改）
VERSION="v1.0.0"
DATE=$(date +%Y-%m-%d)
RELEASE_DIR="release/robot_toolbox"

echo "📦 开始生成发布包..."
echo "   版本: $VERSION"
echo "   日期: $DATE"
echo ""

# 清理旧的发布目录
if [ -d "$RELEASE_DIR" ]; then
    echo "🗑️  清理旧的发布目录..."
    rm -rf "$RELEASE_DIR"
fi

# 创建目录结构
echo "📁 创建目录结构..."
mkdir -p "$RELEASE_DIR/lib"
mkdir -p "$RELEASE_DIR/include/robot_toolbox"
mkdir -p "$RELEASE_DIR/include/third_party"

# 复制库文件
echo "📦 合并并复制库文件..."
mkdir -p $RELEASE_DIR/lib

# 合并静态库
TEMP_DIR="temp_merge"
rm -rf $TEMP_DIR
mkdir -p $TEMP_DIR/toolbox
mkdir -p $TEMP_DIR/controlcan

# 解压并合并
cd $TEMP_DIR/toolbox && ar x ../../build/lib/librobot_toolbox.a && cd ../..
cd $TEMP_DIR/controlcan && ar x ../../third_party/lib/libcontrolcan.a && cd ../..
cd $TEMP_DIR && ar rcs librobot_toolbox.a toolbox/*.o controlcan/*.o && cd ..

# 复制合并后的库
cp $TEMP_DIR/librobot_toolbox.a $RELEASE_DIR/lib/
rm -rf $TEMP_DIR

echo "  ✓ 已将 librobot_toolbox.a 和 libcontrolcan.a 合并为单个库"

# 复制头文件
echo "📄 复制头文件..."
cp include/robot_toolbox/*.h "$RELEASE_DIR/include/robot_toolbox/" 2>/dev/null || true
cp include/robot_toolbox/*.hpp "$RELEASE_DIR/include/robot_toolbox/"
cp third_party/include/*.h "$RELEASE_DIR/include/third_party/"

# 修改 zlg_can.hpp 中的头文件包含路径
sed -i 's|#include "controlcan.h"|#include <third_party/controlcan.h>|g' "$RELEASE_DIR/include/robot_toolbox/zlg_can.hpp"
echo "  ✓ 已修正 zlg_can.hpp 中的头文件路径"

# 复制文档和模板
echo "📝 生成文档..."

# 生成 README.md
cat > "$RELEASE_DIR/README.md" << 'EOFREADME'
# Robot Toolbox - 使用指南

机器人开发工具箱的预编译发布包。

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
├── VERSION.txt                     # 版本信息
└── CMakeLists.txt.template         # CMake 配置模板
```

**重要说明**: 
- ✅ `librobot_toolbox.a` 已合并 `libcontrolcan.a`，无需单独链接
- ⚠️  仍需链接系统库：`usb-1.0` 和 `pthread`

## ⚙️ 系统要求

- Ubuntu 18.04+ (或其他 Linux 发行版)
- GCC 7.0+ (支持 C++14)
- libusb-1.0-0-dev

**安装依赖:**
```bash
sudo apt-get install libusb-1.0-0-dev
```

## 🚀 快速开始

### 方式 1: 直接使用 (推荐)

```bash
# 1. 复制到项目目录
cp -r robot_toolbox /path/to/your/project/libs/

# 2. 修改 CMakeLists.txt
```

```cmake
cmake_minimum_required(VERSION 3.10)
project(YourProject)

set(CMAKE_CXX_STANDARD 14)

# 添加 robot_toolbox
set(ROBOT_TOOLBOX_DIR ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)
include_directories(${ROBOT_TOOLBOX_DIR}/include)

add_executable(your_app main.cpp)

# 链接库 - 只需要一个静态库和两个系统库
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb-1.0
    pthread
)

# 如果使用 ZLG CAN，需要添加 -no-pie 标志
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
```

### 方式 2: 使用 find_library

```cmake
# 设置搜索路径
set(CMAKE_PREFIX_PATH ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)

# 添加头文件
include_directories(${CMAKE_SOURCE_DIR}/libs/robot_toolbox/include)

# 查找库
find_library(ROBOT_TOOLBOX_LIB
    NAMES robot_toolbox
    PATHS ${CMAKE_SOURCE_DIR}/libs/robot_toolbox/lib
    NO_DEFAULT_PATH
)

# 链接
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_LIB}
    usb-1.0
    pthread
)
```

## 📖 API 使用示例

### 数学工具

```cpp
#include <robot_toolbox/math_utils.h>

using namespace robot_toolbox;

// 角度转换
double rad = MathUtils::degToRad(90.0);  // 1.5708
double deg = MathUtils::radToDeg(3.14);  // 179.9

// 数值限幅
double val = MathUtils::clamp(150.0, 0.0, 100.0);  // 100.0

// 线性插值
double result = MathUtils::lerp(0.0, 100.0, 0.5);  // 50.0
```

### ZLG CAN 通信

```cpp
#include <robot_toolbox/zlg_can.hpp>

using namespace robot_toolbox;

// 初始化
ZlgCan can(4, 0, 0);  // 设备类型4, 设备索引0, CAN通道0

if (!can.open()) {
    std::cerr << "打开设备失败" << std::endl;
    return -1;
}

// 发送数据
std::vector<uint8_t> data = {0x01, 0x02, 0x03};
can.send(0x123, data);

// 接收数据
auto frames = can.receive();
for (const auto& frame : frames) {
    std::cout << "ID: 0x" << std::hex << frame.ID << std::endl;
}

// 关闭
can.close();
```

## ⚠️ 常见问题

### 1. 链接错误: undefined reference to `VCI_xxx`

**原因**: 系统库未链接

**解决**:
```cmake
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb-1.0    # 必需!
    pthread    # 必需!
)
```

### 2. 运行时错误: permission denied

**原因**: USB 设备权限不足

**解决**:
```bash
# 添加 udev 规则
sudo bash -c 'echo "SUBSYSTEM==\"usb\", ATTRS{idVendor}==\"04d8\", MODE=\"0666\"" > /etc/udev/rules.d/99-zlgcan.rules'
sudo udevadm control --reload-rules
```

### 3. 链接错误: relocation error

**原因**: PIE 冲突

**解决**:
```cmake
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
```

## 📝 更新日志

参见 VERSION.txt 文件。

## 📄 许可证

参见原项目许可证。
EOFREADME

# 获取文件大小
TOOLBOX_SIZE=$(ls -lh build/lib/librobot_toolbox.a | awk '{print $5}')
CONTROLCAN_SIZE=$(ls -lh third_party/lib/libcontrolcan.a | awk '{print $5}')

# 生成版本文件
cat > "$RELEASE_DIR/VERSION.txt" << EOF
robot_toolbox $VERSION
====================

构建信息
--------
编译日期: $DATE
编译器: GCC $(gcc -dumpversion)
C++ 标准: C++14
平台: $(uname -s) $(uname -m)
系统: $(lsb_release -ds 2>/dev/null || echo "Linux")

库文件
------
librobot_toolbox.a    $TOOLBOX_SIZE
libcontrolcan.a       $CONTROLCAN_SIZE

功能模块
--------
✓ MathUtils - 数学工具
✓ ZlgCan - ZLG CAN 通信

系统依赖
--------
- libusb-dev (必需)
- pthread (通常已安装)

注意事项
--------
1. 使用 ZLG CAN 时必须添加 -no-pie 链接标志
2. 仅支持 Linux 平台
3. 需要 USB 设备权限才能访问 CAN 硬件

更多信息
--------
GitHub: https://github.com/yuhang0131/robot_toolbox
文档: README.md
EOF

echo ""
echo "✅ 发布包生成完成！"
echo ""
echo "📦 发布包位置: $RELEASE_DIR"
echo ""
echo "📊 发布包信息："
echo "  库文件大小: $(du -h $RELEASE_DIR/lib/librobot_toolbox.a | cut -f1)"
echo "  头文件数量: $(find $RELEASE_DIR/include -name "*.h" -o -name "*.hpp" | wc -l)"
echo ""
echo "🚀 使用方法:"
echo "   1. 复制整个 $RELEASE_DIR 目录到其他项目"
echo "   2. 参考 README.md 进行配置"
echo "   3. 或者打包: tar -czf robot_toolbox-$VERSION.tar.gz -C release robot_toolbox"
echo ""
echo "=========================================="
