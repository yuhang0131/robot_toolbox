#!/bin/bash
# 一键编译、合并和发布脚本
# 使用方法: ./build_and_release.sh [clean]
# 参数说明:
#   clean - 清理所有构建产物后重新编译

set -e  # 遇到错误立即退出

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 配置
VERSION="v1.0.0"
BUILD_DIR="build"
RELEASE_BASE="release"
RELEASE_DIR="$RELEASE_BASE/robot_toolbox"
DATE=$(date +%Y-%m-%d)

echo -e "${BLUE}=========================================="
echo "  Robot Toolbox 一键编译发布脚本"
echo "==========================================${NC}"
echo ""
echo -e "${GREEN}版本: $VERSION${NC}"
echo -e "${GREEN}日期: $DATE${NC}"
echo ""

# 处理清理参数
if [ "$1" == "clean" ]; then
    echo -e "${YELLOW}🧹 清理构建目录...${NC}"
    rm -rf $BUILD_DIR
    rm -rf $RELEASE_BASE
    echo -e "${GREEN}  ✓ 清理完成${NC}"
    echo ""
fi

# ============================================
# 第一步：编译项目
# ============================================
echo -e "${BLUE}🔨 第一步：编译项目${NC}"
echo "----------------------------------------"

# 创建构建目录
if [ ! -d "$BUILD_DIR" ]; then
    echo "创建构建目录..."
    mkdir -p $BUILD_DIR
fi

# 配置 CMake
echo "配置 CMake..."
cd $BUILD_DIR
cmake .. > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo -e "${RED}❌ CMake 配置失败${NC}"
    exit 1
fi
echo -e "${GREEN}  ✓ CMake 配置成功${NC}"

# 编译
echo "编译项目..."
make -j$(nproc) > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo -e "${RED}❌ 编译失败，请检查错误信息：${NC}"
    make
    exit 1
fi
echo -e "${GREEN}  ✓ 编译成功${NC}"

# 检查生成的库文件
if [ ! -f "lib/librobot_toolbox.a" ]; then
    echo -e "${RED}❌ 未找到编译生成的库文件${NC}"
    exit 1
fi

TOOLBOX_SIZE=$(du -h lib/librobot_toolbox.a | cut -f1)
echo -e "${GREEN}  ✓ librobot_toolbox.a (${TOOLBOX_SIZE})${NC}"

cd ..
echo ""

# ============================================
# 第二步：合并静态库
# ============================================
echo -e "${BLUE}🔗 第二步：合并静态库${NC}"
echo "----------------------------------------"

TEMP_DIR="temp_merge"
rm -rf $TEMP_DIR
mkdir -p $TEMP_DIR/toolbox
mkdir -p $TEMP_DIR/controlcan

echo "解压 librobot_toolbox.a..."
cd $TEMP_DIR/toolbox
ar x ../../$BUILD_DIR/lib/librobot_toolbox.a > /dev/null 2>&1
TOOLBOX_OBJECTS=$(ls -1 *.o | wc -l)
echo -e "${GREEN}  ✓ 提取 ${TOOLBOX_OBJECTS} 个目标文件${NC}"
cd ../..

echo "解压 libcontrolcan.a..."
cd $TEMP_DIR/controlcan
ar x ../../third_party/lib/libcontrolcan.a > /dev/null 2>&1
CONTROLCAN_OBJECTS=$(ls -1 *.o | wc -l)
echo -e "${GREEN}  ✓ 提取 ${CONTROLCAN_OBJECTS} 个目标文件${NC}"
cd ../..

echo "合并目标文件..."
cd $TEMP_DIR
ar rcs librobot_toolbox.a toolbox/*.o controlcan/*.o > /dev/null 2>&1
MERGED_SIZE=$(du -h librobot_toolbox.a | cut -f1)
echo -e "${GREEN}  ✓ 合并完成 (${MERGED_SIZE})${NC}"
cd ..

echo ""

# ============================================
# 第三步：生成发布包
# ============================================
echo -e "${BLUE}📦 第三步：生成发布包${NC}"
echo "----------------------------------------"

# 清理旧的发布目录
if [ -d "$RELEASE_DIR" ]; then
    echo "清理旧的发布目录..."
    rm -rf $RELEASE_DIR
fi

# 创建目录结构
echo "创建目录结构..."
mkdir -p $RELEASE_DIR/lib
mkdir -p $RELEASE_DIR/include/robot_toolbox
mkdir -p $RELEASE_DIR/include/third_party

# 复制合并后的库
echo "复制库文件..."
cp $TEMP_DIR/librobot_toolbox.a $RELEASE_DIR/lib/
echo -e "${GREEN}  ✓ librobot_toolbox.a → release/robot_toolbox/lib/${NC}"

# 复制头文件
echo "复制头文件..."
cp include/robot_toolbox/*.h "$RELEASE_DIR/include/robot_toolbox/" 2>/dev/null || true
cp include/robot_toolbox/*.hpp "$RELEASE_DIR/include/robot_toolbox/"
cp third_party/include/*.h "$RELEASE_DIR/include/third_party/"

# 修正头文件包含路径
sed -i 's|#include "controlcan.h"|#include <third_party/controlcan.h>|g' "$RELEASE_DIR/include/robot_toolbox/zlg_can.hpp"
echo -e "${GREEN}  ✓ 头文件复制完成并修正包含路径${NC}"

# 清理临时文件
rm -rf $TEMP_DIR

echo ""

# ============================================
# 第四步：生成文档
# ============================================
echo -e "${BLUE}📝 第四步：生成文档${NC}"
echo "----------------------------------------"

# 获取系统信息
GCC_VERSION=$(gcc -dumpversion)
SYSTEM_INFO=$(lsb_release -ds 2>/dev/null || echo "Linux")
ARCH=$(uname -m)

# 生成 VERSION.txt
cat > "$RELEASE_DIR/VERSION.txt" << EOF
robot_toolbox $VERSION
====================

构建信息
--------
编译日期: $DATE
编译器: GCC $GCC_VERSION
C++ 标准: C++14
平台: $(uname -s) $ARCH
系统: $SYSTEM_INFO

库文件
------
librobot_toolbox.a    $MERGED_SIZE (已合并 libcontrolcan.a)

功能模块
--------
✓ MathUtils - 数学工具
✓ ZlgCan - ZLG CAN 通信

系统依赖
--------
- libusb-dev (libusb-0.1, 必需)
- pthread (通常已安装)

注意事项
--------
1. 库文件已合并，无需单独链接 libcontrolcan.a
2. 仍需链接系统库: usb 和 pthread
3. 使用 ZLG CAN 时需要添加 -no-pie 链接标志
4. 注意使用 libusb-0.1 而不是 libusb-1.0

更多信息
--------
详见 README.md
EOF
echo -e "${GREEN}  ✓ VERSION.txt${NC}"

# 生成 README.md
cat > "$RELEASE_DIR/README.md" << 'EOF'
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
EOF
echo -e "${GREEN}  ✓ README.md${NC}"

# 生成 CMakeLists.txt 模板
cat > "$RELEASE_DIR/CMakeLists.txt.template" << 'EOF'
# Robot Toolbox CMake 配置模板
# 复制此文件内容到你的 CMakeLists.txt 中

cmake_minimum_required(VERSION 3.10)
project(YourProject)

set(CMAKE_CXX_STANDARD 14)

# 设置 robot_toolbox 路径
set(ROBOT_TOOLBOX_DIR ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)

# 添加头文件
include_directories(${ROBOT_TOOLBOX_DIR}/include)

# 创建可执行文件
add_executable(your_app main.cpp)

# 链接
target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb        # libusb-0.1
    pthread
)

# 如果使用 ZLG CAN，添加 -no-pie
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
EOF
echo -e "${GREEN}  ✓ CMakeLists.txt.template${NC}"

echo ""

# ============================================
# 第五步：生成统计信息
# ============================================
echo -e "${BLUE}📊 第五步：生成统计信息${NC}"
echo "----------------------------------------"

HEADER_COUNT=$(find $RELEASE_DIR/include -name "*.h" -o -name "*.hpp" | wc -l)
TOTAL_SIZE=$(du -sh $RELEASE_DIR | cut -f1)

echo -e "${GREEN}库文件大小:${NC} $MERGED_SIZE"
echo -e "${GREEN}头文件数量:${NC} $HEADER_COUNT"
echo -e "${GREEN}发布包大小:${NC} $TOTAL_SIZE"
echo -e "${GREEN}发布包位置:${NC} $RELEASE_DIR"

echo ""

# ============================================
# 完成
# ============================================
echo -e "${GREEN}=========================================="
echo "  ✅ 发布包生成完成！"
echo "==========================================${NC}"
echo ""
echo -e "${YELLOW}📦 发布包位置:${NC}"
echo "   $RELEASE_DIR"
echo ""
echo -e "${YELLOW}📂 目录结构:${NC}"
find $RELEASE_DIR -type f | sed 's|^|   |'
echo ""
echo -e "${YELLOW}🚀 使用方法:${NC}"
echo "   1. 复制到其他项目:"
echo "      cp -r $RELEASE_DIR /path/to/project/libs/"
echo ""
echo "   2. 打包分发:"
echo "      tar -czf robot_toolbox-$VERSION.tar.gz -C $RELEASE_BASE robot_toolbox"
echo ""
echo "   3. 提交到 Git:"
echo "      git add $RELEASE_BASE"
echo "      git commit -m \"Release $VERSION\""
echo ""
echo -e "${GREEN}✨ 大功告成！${NC}"
echo ""
