# 项目配置更改记录

## 2025-10-27: 简化为静态库构建

### 修改原因
由于 ZLG CAN 的 `libcontrolcan.a` 不支持 PIC (Position Independent Code)，无法链接到动态库，因此项目改为仅生成静态库。

### 主要修改

#### 1. CMakeLists.txt
**移除**:
- `add_library(${PROJECT_NAME}_static STATIC ${SOURCES})`
- `add_library(${PROJECT_NAME}_shared SHARED ${SOURCES})`
- 两个库的分别配置

**修改为**:
- `add_library(${PROJECT_NAME} STATIC ${SOURCES})`
- 单一静态库配置
- 直接链接 controlcan、libusb 和 pthread

#### 2. examples/CMakeLists.txt
**修改**:
- `target_link_libraries(xxx ${PROJECT_NAME}_static)` → `target_link_libraries(xxx ${PROJECT_NAME})`

#### 3. tests/CMakeLists.txt
**修改**:
- `target_link_libraries(test_math_utils ${PROJECT_NAME}_static)` → `target_link_libraries(test_math_utils ${PROJECT_NAME})`

#### 4. 文档更新
- README.md: 移除动态库说明
- ZLG_CAN_INTEGRATION.md: 简化库配置说明
- BUILD_SUMMARY.md: 更新编译结果

### 编译结果

**之前**:
```
build/lib/librobot_toolbox.a    # 373KB (静态库)
build/lib/librobot_toolbox.so   # 252KB (动态库，不含 ZLG CAN)
```

**现在**:
```
build/lib/librobot_toolbox.a    # 373KB (静态库，完整功能)
```

### 使用变化

**之前**:
```cmake
target_link_libraries(your_program ${PROJECT_NAME}_static)
```

**现在**:
```cmake
target_link_libraries(your_program robot_toolbox)
# 或使用完整路径
target_link_libraries(your_program /path/to/librobot_toolbox.a)
```

### 优点

1. **简化配置**: 不再需要维护两个库目标
2. **避免混淆**: 用户不会错误地使用不完整的动态库
3. **清晰明确**: 所有功能都在静态库中，包括 ZLG CAN
4. **减少编译时间**: 只编译一个库目标

### 向后兼容性

⚠️ **不兼容变更**: 如果之前的代码使用了 `robot_toolbox_static` 或 `robot_toolbox_shared`，需要修改为 `robot_toolbox`。

### 验证

编译和测试均通过：
```bash
✅ 静态库生成成功
✅ 示例程序编译通过
✅ 测试程序运行通过
✅ 库依赖正确（libusb、pthread）
```

---
最后更新: 2025-10-27
