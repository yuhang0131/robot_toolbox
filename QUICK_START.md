# Robot Toolbox - 快速使用指南

## 🚀 一键编译发布

```bash
# 首次编译或完全重新编译
./build_and_release.sh clean

# 增量编译（如果已经编译过）
./build_and_release.sh
```

## 📦 发布包位置

编译完成后，发布包位于：
```
release/robot_toolbox/
├── lib/
│   └── librobot_toolbox.a       # 静态库（已合并所有依赖）
├── include/                      # 头文件
│   ├── robot_toolbox/
│   └── third_party/
├── README.md                     # 完整使用文档
├── VERSION.txt                   # 版本信息
└── CMakeLists.txt.template       # CMake 配置模板
```

## 🔧 在其他项目中使用

### 方法 1: 直接复制

```bash
# 复制发布包到你的项目
cp -r release/robot_toolbox /path/to/your/project/libs/
```

### 方法 2: 打包分发

```bash
# 创建 tar.gz 包
tar -czf robot_toolbox-v1.0.0.tar.gz -C release robot_toolbox

# 在目标项目中解压
tar -xzf robot_toolbox-v1.0.0.tar.gz -C /path/to/project/libs/
```

### 方法 3: Git 提交

```bash
# 提交发布包到仓库
git add release/robot_toolbox
git commit -m "Release v1.0.0"
git push

# 其他开发者克隆后直接使用
```

## 💻 CMakeLists.txt 配置

```cmake
# 添加到你的 CMakeLists.txt
set(ROBOT_TOOLBOX_DIR ${CMAKE_SOURCE_DIR}/libs/robot_toolbox)

include_directories(${ROBOT_TOOLBOX_DIR}/include)

target_link_libraries(your_app
    ${ROBOT_TOOLBOX_DIR}/lib/librobot_toolbox.a
    usb        # libusb-0.1
    pthread
)

# 如果使用 ZLG CAN
set_target_properties(your_app PROPERTIES LINK_FLAGS "-no-pie")
```

## 📝 代码示例

```cpp
#include <robot_toolbox/math_utils.h>
#include <robot_toolbox/zlg_can.hpp>

using namespace robot_toolbox;

int main() {
    // 数学工具
    double rad = MathUtils::degToRad(90.0);
    
    // ZLG CAN
    ZlgCan can(500, 500);
    can.open();
    
    return 0;
}
```

## ⚙️ 系统依赖

安装必需的系统库：

```bash
sudo apt-get install libusb-dev
```

## 🔍 脚本功能详解

`build_and_release.sh` 自动完成以下步骤：

1. **编译项目** 
   - 运行 CMake 配置
   - 多核编译加速
   - 生成 librobot_toolbox.a

2. **合并静态库**
   - 解压 librobot_toolbox.a 和 libcontrolcan.a
   - 合并所有 .o 目标文件
   - 生成单一静态库

3. **生成发布包**
   - 创建标准目录结构
   - 复制库文件和头文件
   - 修正头文件包含路径

4. **生成文档**
   - VERSION.txt（版本和构建信息）
   - README.md（使用指南）
   - CMakeLists.txt.template（配置模板）

5. **统计信息**
   - 库文件大小
   - 头文件数量
   - 发布包总大小

## ❓ 常见问题

### Q: 修改代码后如何重新发布？

```bash
# 增量编译（快）
./build_and_release.sh

# 或完全重新编译（慢但更干净）
./build_and_release.sh clean
```

### Q: 如何验证发布包？

```bash
# 查看库文件符号
nm -C release/robot_toolbox/lib/librobot_toolbox.a | grep "T VCI_"

# 查看未定义符号（应该只有系统库）
nm -C release/robot_toolbox/lib/librobot_toolbox.a | grep " U "
```

### Q: 发布包可以跨平台使用吗？

不可以。静态库是平台相关的，需要在目标平台上重新编译：
- Linux x86_64 上编译的库只能在 Linux x86_64 上使用
- 如需支持其他平台，需在对应平台上运行编译脚本

## 📚 更多信息

- 完整 API 文档：`release/robot_toolbox/README.md`
- 部署说明：`DEPLOYMENT.md`
- 项目源码：`src/` 和 `include/`

## 🎯 下次更新流程

1. 修改源代码（`src/`, `include/`）
2. 运行 `./build_and_release.sh`
3. 测试发布包
4. 提交到 Git：`git add release/ && git commit -m "Update release"`

---

**提示**: 第一次运行建议使用 `./build_and_release.sh clean` 确保环境干净。
