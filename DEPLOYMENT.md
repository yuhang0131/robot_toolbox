# Robot Toolbox 部署说明

## ✅ 关键结论

### 问题：静态库是否还需要引用 third_party？

**答案：是的，但只需一个合并后的静态库**

### 静态库的特性

1. **静态库 (.a) 不会自动包含依赖**
   - `librobot_toolbox.a` 包含 robot_toolbox 的代码
   - `libcontrolcan.a` 包含 ZLG CAN 驱动代码
   - 两者都是目标文件 (.o) 的归档，不会互相包含

2. **链接时机**
   - 静态库中的符号在编译时不会被解析
   - 只有在链接最终可执行文件时才会解析所有符号
   - 因此必须提供所有依赖的静态库

## 📦 解决方案：合并静态库

我们的方案是**将两个静态库合并为一个**：

```bash
# 解压两个库
ar x librobot_toolbox.a
ar x libcontrolcan.a

# 合并所有 .o 文件
ar rcs librobot_toolbox_merged.a *.o
```

### 优势

✅ 用户只需链接一个 `.a` 文件  
✅ 简化 CMakeLists.txt 配置  
✅ 减少部署复杂度  
⚠️ 但仍需链接系统库（libusb, pthread）

## 🚀 使用方式

### 在其他项目中

```cmake
# CMakeLists.txt
target_link_libraries(your_app
    ${CMAKE_SOURCE_DIR}/libs/robot_toolbox/lib/librobot_toolbox.a
    usb        # libusb-0.1 (必需)
    pthread    # POSIX 线程 (必需)
)

# 如果使用 ZLG CAN，添加
set_target_properties(your_app PROPERTIES
    LINK_FLAGS "-no-pie"
)
```

### 系统依赖

```bash
sudo apt-get install libusb-dev
```

**重要**: 是 `libusb-0.1` (通过 libusb-dev)，不是 `libusb-1.0`

## 🔍 符号验证

查看合并后的库包含所有符号：

```bash
# 查看 ZLG CAN 符号（已定义）
nm -C librobot_toolbox.a | grep "T VCI_"

# 查看未定义符号（需要系统库）
nm -C librobot_toolbox.a | grep " U "
# 应该只有：sqrt, pthread_*, usb_* 等系统符号
```

## 📁 发布包结构

```
release/robot_toolbox/
├── lib/
│   └── librobot_toolbox.a       # 已合并 libcontrolcan.a
├── include/
│   ├── robot_toolbox/
│   │   ├── math_utils.h
│   │   └── zlg_can.hpp          # 已修正包含路径
│   └── third_party/
│       └── controlcan.h
├── README.md                     # 完整使用文档
└── VERSION.txt                   # 版本信息
```

## ⚙️ 自动化脚本

```bash
# 编译项目
mkdir -p build && cd build
cmake .. && make

# 生成发布包（自动合并静态库）
cd ..
./make_release.sh
```

脚本会自动：
1. 解压两个静态库
2. 合并所有 .o 文件
3. 创建新的 librobot_toolbox.a
4. 修正头文件包含路径
5. 生成完整文档

## ✅ 验证

创建测试项目验证：

```bash
# 复制发布包
cp -r release/robot_toolbox /path/to/test_project/libs/

# 在 CMakeLists.txt 中配置
target_link_libraries(test_app
    ${CMAKE_SOURCE_DIR}/libs/robot_toolbox/lib/librobot_toolbox.a
    usb
    pthread
)

# 编译运行
mkdir build && cd build
cmake .. && make
./test_app  # 成功！
```

## 📝 总结

1. **是否需要 third_party？**  
   ✅ 不需要单独的 `libcontrolcan.a`（已合并）  
   ✅ 需要 `controlcan.h` 头文件（在 include/third_party/）  
   ⚠️ 需要系统库 `usb` 和 `pthread`

2. **部署步骤**  
   1. 复制整个 `robot_toolbox/` 目录
   2. 在 CMakeLists.txt 中链接 `.a` 文件 + 系统库
   3. 添加 `-no-pie` 标志（如果使用 ZLG CAN）
   4. 完成！

3. **优势**  
   - 单一静态库，易于管理
   - 完整文档和示例
   - 自动化脚本简化流程
