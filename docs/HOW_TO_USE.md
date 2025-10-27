# 如何在其他项目中使用 robot_toolbox

本文档介绍如何在你的项目中引用 `robot_toolbox` 库和头文件。

## 🎯 方法概览

有三种主要方法使用本库：

1. **方法一：使用 install 安装**（推荐，最规范）
2. **方法二：直接引用源代码目录**（开发时方便）
3. **方法三：手动复制文件**（不推荐）

---

## 📦 方法一：使用 install 安装（推荐）

### 1.1 安装库和头文件

```bash
cd /path/to/robot_toolbox/build
sudo make install
```

默认安装位置：
- 库文件：`/usr/local/lib/librobot_toolbox.a`
- 头文件：`/usr/local/include/robot_toolbox/*.h` 和 `*.hpp`
- 第三方头文件：需要单独处理（见下文）

### 1.2 自定义安装路径

```bash
cd /path/to/robot_toolbox/build
cmake -DCMAKE_INSTALL_PREFIX=/your/custom/path ..
make
make install
```

安装后的目录结构：
```
/your/custom/path/
├── lib/
│   └── librobot_toolbox.a
└── include/
    └── robot_toolbox/
        ├── math_utils.h
        ├── kinematics.h
        ├── trajectory.h
        └── zlg_can.hpp
```

### 1.3 在你的项目中使用

#### CMakeLists.txt 配置：
```cmake
cmake_minimum_required(VERSION 3.10)
project(my_robot_project)

set(CMAKE_CXX_STANDARD 14)

# 如果使用自定义安装路径
set(ROBOT_TOOLBOX_DIR "/your/custom/path")

# 包含头文件目录
include_directories(${ROBOT_TOOLBOX_DIR}/include)
# ZLG CAN 需要 controlcan.h
include_directories(/path/to/robot_toolbox/third_party/include)

# 查找库
find_library(ROBOT_TOOLBOX 
    NAMES robot_toolbox
    PATHS ${ROBOT_TOOLBOX_DIR}/lib
)

add_executable(my_program main.cpp)

# 链接库
target_link_libraries(my_program 
    ${ROBOT_TOOLBOX}
    usb      # ZLG CAN 依赖
    pthread  # 线程库
)

# 如果使用 ZLG CAN，禁用 PIE
if(USE_ZLG_CAN)
    set_target_properties(my_program PROPERTIES
        POSITION_INDEPENDENT_CODE OFF
        LINK_FLAGS "-no-pie"
    )
endif()
```

#### 直接编译：
```bash
g++ my_program.cpp \
    -I/your/custom/path/include \
    -I/path/to/robot_toolbox/third_party/include \
    -L/your/custom/path/lib \
    -lrobot_toolbox \
    -lusb -lpthread \
    -no-pie \
    -o my_program
```

---

## 🔧 方法二：直接引用源代码目录（开发时推荐）

**优点**：不需要安装，头文件和库始终保持同步

### 2.1 在你的 CMakeLists.txt 中：

```cmake
cmake_minimum_required(VERSION 3.10)
project(my_robot_project)

set(CMAKE_CXX_STANDARD 14)

# 设置 robot_toolbox 路径
set(ROBOT_TOOLBOX_ROOT "/home/yuhang/Code/robot_toolbox")

# 包含头文件
include_directories(${ROBOT_TOOLBOX_ROOT}/include)
include_directories(${ROBOT_TOOLBOX_ROOT}/third_party/include)

# 查找编译好的库
find_library(ROBOT_TOOLBOX 
    NAMES robot_toolbox
    PATHS ${ROBOT_TOOLBOX_ROOT}/build/lib
    NO_DEFAULT_PATH
)

if(NOT ROBOT_TOOLBOX)
    message(FATAL_ERROR "Cannot find robot_toolbox library. Please build it first.")
endif()

add_executable(my_program main.cpp)

target_link_libraries(my_program 
    ${ROBOT_TOOLBOX}
    usb
    pthread
)

# 如果使用 ZLG CAN
set_target_properties(my_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

### 2.2 使用示例代码：

```cpp
// my_program.cpp
#include "robot_toolbox/math_utils.h"
#include "robot_toolbox/zlg_can.hpp"
#include <iostream>

int main() {
    // 使用数学工具
    double rad = robot_toolbox::MathUtils::degToRad(90.0);
    std::cout << "90 degrees = " << rad << " radians" << std::endl;
    
    // 使用 ZLG CAN
    try {
        robot_toolbox::ZlgCan can(500, 500);
        std::vector<uint8_t> data = {0x01, 0x02, 0x03};
        can.can1_send(0x123, data);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
```

---

## 🔗 方法三：使用 CMake 子项目（推荐用于源码依赖）

如果你想将 `robot_toolbox` 作为子项目包含：

### 3.1 使用 add_subdirectory

```cmake
# 你的项目 CMakeLists.txt
cmake_minimum_required(VERSION 3.10)
project(my_robot_project)

# 添加 robot_toolbox 作为子项目
add_subdirectory(/path/to/robot_toolbox robot_toolbox_build)

# 创建你的程序
add_executable(my_program main.cpp)

# 链接库（头文件路径会自动包含）
target_link_libraries(my_program robot_toolbox)

# 如果使用 ZLG CAN
set_target_properties(my_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

### 3.2 使用 Git Submodule

```bash
# 在你的项目根目录
git submodule add https://github.com/yuhang0131/robot_toolbox.git third_party/robot_toolbox
git submodule update --init --recursive
```

然后在 CMakeLists.txt 中：
```cmake
add_subdirectory(third_party/robot_toolbox)
target_link_libraries(my_program robot_toolbox)
```

---

## 📋 方法四：手动复制（不推荐）

如果实在需要手动复制：

### 4.1 需要复制的文件

```bash
# 创建目标目录
mkdir -p my_project/include/robot_toolbox
mkdir -p my_project/include/third_party
mkdir -p my_project/lib

# 复制头文件
cp -r /path/to/robot_toolbox/include/robot_toolbox/* my_project/include/robot_toolbox/

# 复制第三方头文件（如果使用 ZLG CAN）
cp /path/to/robot_toolbox/third_party/include/controlcan.h my_project/include/third_party/

# 复制库文件
cp /path/to/robot_toolbox/build/lib/librobot_toolbox.a my_project/lib/

# 复制第三方库（如果使用 ZLG CAN）
cp /path/to/robot_toolbox/third_party/lib/libcontrolcan.a my_project/lib/
```

### 4.2 使用复制的文件

```cmake
cmake_minimum_required(VERSION 3.10)
project(my_robot_project)

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/include/third_party)

add_executable(my_program main.cpp)

target_link_libraries(my_program 
    ${CMAKE_SOURCE_DIR}/lib/librobot_toolbox.a
    ${CMAKE_SOURCE_DIR}/lib/libcontrolcan.a
    usb
    pthread
)

set_target_properties(my_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

---

## ⚠️ 重要注意事项

### 1. 第三方依赖

如果使用 ZLG CAN 功能，必须包含：
- **头文件**：`third_party/include/controlcan.h`
- **库文件**：`third_party/lib/libcontrolcan.a`
- **系统库**：`libusb-dev` (需要安装)

### 2. 编译选项

使用 ZLG CAN 时必须添加：
```cmake
set_target_properties(your_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

### 3. 链接顺序

正确的链接顺序：
```cmake
target_link_libraries(your_program
    robot_toolbox     # 主库
    usb              # ZLG CAN 依赖
    pthread          # 线程库
)
```

### 4. 版本管理

**建议**：
- 使用方法一（install）或方法三（子项目）
- 不要手动复制文件（难以维护和更新）
- 使用 Git 标签管理版本

---

## 🧪 测试你的配置

创建一个简单的测试程序：

```cpp
// test_integration.cpp
#include "robot_toolbox/math_utils.h"
#include <iostream>

int main() {
    std::cout << "Testing robot_toolbox integration..." << std::endl;
    
    double rad = robot_toolbox::MathUtils::degToRad(180.0);
    std::cout << "180 degrees = " << rad << " radians" << std::endl;
    
    if (std::abs(rad - 3.14159265) < 0.0001) {
        std::cout << "✅ Integration successful!" << std::endl;
        return 0;
    } else {
        std::cout << "❌ Integration failed!" << std::endl;
        return 1;
    }
}
```

编译测试：
```bash
g++ test_integration.cpp \
    -I/path/to/include \
    -L/path/to/lib \
    -lrobot_toolbox \
    -lusb -lpthread \
    -o test_integration

./test_integration
```

---

## 📚 推荐方式总结

| 场景 | 推荐方法 | 原因 |
|------|----------|------|
| 生产环境部署 | 方法一 (install) | 规范、清晰、易于管理 |
| 开发调试 | 方法二 (直接引用) | 无需安装、实时同步 |
| 开源项目 | 方法三 (子项目/submodule) | 源码可见、版本可控 |
| 快速测试 | 方法二 (直接引用) | 最快速、最简单 |

**不推荐**：手动复制文件（方法四），除非特殊情况必须这样做。

---

## 🔍 故障排查

### 找不到头文件
```bash
# 检查路径
ls /path/to/include/robot_toolbox/
# 应该看到: math_utils.h, kinematics.h, trajectory.h, zlg_can.hpp
```

### 链接错误
```bash
# 检查库文件
ls -lh /path/to/lib/librobot_toolbox.a
# 检查符号
nm /path/to/lib/librobot_toolbox.a | grep MathUtils
```

### USB 相关错误
```bash
# 安装依赖
sudo apt install libusb-dev

# 检查安装
dpkg -l | grep libusb
```

---

**最后更新**: 2025-10-27
