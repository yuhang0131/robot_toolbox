# 编译配置总结

## ✅ 已完成的配置

### 1. CMakeLists.txt 修改
- ✅ 添加 `third_party/include` 到包含路径
- ✅ 查找并链接 `libcontrolcan.a`
- ✅ 查找并链接 `libusb`
- ✅ 配置静态库正确链接所有依赖
- ✅ 动态库避免链接不兼容的静态库

### 2. 依赖库安装
- ✅ libusb-dev (USB 通信库)

### 3. 示例程序
- ✅ 创建 `zlg_can_example.cpp`
- ✅ 配置禁用 PIE (-no-pie)

### 4. 文档
- ✅ ZLG_CAN_INTEGRATION.md (详细集成说明)
- ✅ 更新 README.md

## 📊 编译结果

```bash
# 库文件
build/lib/librobot_toolbox.a    # 373KB (静态库，包含 ZLG CAN)

# 可执行文件
build/bin/math_utils_example    # 26KB
build/bin/test_math_utils       # 31KB
build/bin/zlg_can_example       # 194KB
```

> **注意**: 由于 libcontrolcan.a 不支持 PIC，项目仅生成静态库。

## 🔑 关键配置点

### 包含路径
```cmake
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/third_party/include)
```

### 库查找
```cmake
find_library(CONTROLCAN_LIB 
    NAMES controlcan libcontrolcan
    PATHS ${PROJECT_SOURCE_DIR}/third_party/lib
    NO_DEFAULT_PATH
)
find_library(USB_LIB usb)
```

### 静态库链接
```cmake
target_link_libraries(${PROJECT_NAME} PUBLIC 
    ${CONTROLCAN_LIB}  # libcontrolcan.a
    ${USB_LIB}         # libusb
    pthread            # 线程库
)
```

> **注意**: 项目仅生成静态库 `librobot_toolbox.a`

### 示例程序配置
```cmake
add_executable(zlg_can_example zlg_can_example.cpp)
target_link_libraries(zlg_can_example ${PROJECT_NAME}_static)
set_target_properties(zlg_can_example PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

## 📝 使用方法

### 编译项目
```bash
./build.sh
# 或
cd build && cmake .. && make -j$(nproc)
```

### 在其他项目中使用
```cmake
# 包含头文件
include_directories(/path/to/robot_toolbox/include)
include_directories(/path/to/robot_toolbox/third_party/include)

# 链接库
target_link_libraries(your_program
    /path/to/robot_toolbox/build/lib/librobot_toolbox.a
    usb
    pthread
)

# 如果使用 ZLG CAN，禁用 PIE
set_target_properties(your_program PROPERTIES
    POSITION_INDEPENDENT_CODE OFF
    LINK_FLAGS "-no-pie"
)
```

## ⚠️ 重要提示

1. **仅生成静态库**
   - `librobot_toolbox.a` ✅ (包含完整功能)
   - 不再生成动态库

2. **需要禁用 PIE**
   - 所有使用 ZLG CAN 的可执行文件必须添加 `-no-pie` 标志

3. **依赖 libusb**
   - 必须安装 `libusb-dev`
   - 运行时需要 USB 设备权限

4. **VS Code IntelliSense**
   - 已在 `.vscode/c_cpp_properties.json` 中添加 `third_party/include`
   - 代码补全和跳转功能正常工作

## 🐛 常见问题

### Q: 编译时提示找不到 libcontrolcan.a
A: 确保文件在 `third_party/lib/libcontrolcan.a`

### Q: undefined reference to usb_*
A: 安装 libusb-dev: `sudo apt install libusb-dev`

### Q: relocation R_X86_64_32S error
A: 在 CMakeLists.txt 中添加 `-no-pie` 标志

### Q: 动态库可以使用 ZLG CAN 吗？
A: 项目已改为仅生成静态库，不再提供动态库版本

## ✨ 下一步

- [ ] 添加 ZLG CAN 单元测试
- [ ] 完善 ZLG CAN 错误处理
- [ ] 添加更多 CAN 通信示例
- [ ] 考虑支持其他 CAN 硬件

---
生成时间: 2025-10-27
