# VS Code 快速使用指南

## ⚡ 快捷键速查

### 代码导航
| 功能 | 快捷键 | 说明 |
|------|--------|------|
| 跳转到定义 | `F12` | 跳转到函数/类/变量的定义处 |
| 查看定义 | `Alt+F12` | 在弹出窗口中预览定义 |
| 返回 | `Alt+←` | 返回上一个位置 |
| 前进 | `Alt+→` | 前进到下一个位置 |
| 查找所有引用 | `Shift+F12` | 查看符号在哪些地方被使用 |
| 转到符号 | `Ctrl+Shift+O` | 在当前文件中搜索符号 |
| 全局搜索符号 | `Ctrl+T` | 在整个工作区搜索符号 |

### 代码编辑
| 功能 | 快捷键 | 说明 |
|------|--------|------|
| 代码补全 | `Ctrl+Space` | 触发智能代码补全 |
| 参数提示 | `Ctrl+Shift+Space` | 显示函数参数提示 |
| 重命名符号 | `F2` | 重命名所有引用 |
| 格式化文档 | `Shift+Alt+F` | 格式化整个文件 |
| 格式化选区 | `Ctrl+K Ctrl+F` | 格式化选中的代码 |
| 注释/取消注释 | `Ctrl+/` | 切换行注释 |
| 块注释 | `Shift+Alt+A` | 切换块注释 |

### 构建和调试
| 功能 | 快捷键 | 说明 |
|------|--------|------|
| 构建项目 | `Ctrl+Shift+B` | 编译项目 |
| 开始调试 | `F5` | 启动调试会话 |
| 运行（不调试） | `Ctrl+F5` | 直接运行程序 |
| 切换断点 | `F9` | 在当前行设置/取消断点 |
| 单步跳过 | `F10` | 执行下一行（不进入函数） |
| 单步进入 | `F11` | 进入函数内部 |
| 单步跳出 | `Shift+F11` | 跳出当前函数 |
| 继续执行 | `F5` | 继续执行到下一个断点 |

### 其他常用
| 功能 | 快捷键 | 说明 |
|------|--------|------|
| 命令面板 | `Ctrl+Shift+P` | 打开命令面板 |
| 快速打开文件 | `Ctrl+P` | 快速搜索并打开文件 |
| 切换终端 | `` Ctrl+` `` | 打开/关闭集成终端 |
| 多行编辑 | `Alt+Click` | 添加多个光标 |

## 🎯 实际使用示例

### 1. 查看函数定义
假设你在 `examples/math_utils_example.cpp` 中看到了 `MathUtils::degToRad()`：
1. 将光标放在 `degToRad` 上
2. 按 `F12` 跳转到 `include/robot_toolbox/math_utils.h` 的声明
3. 再按 `F12` 跳转到 `src/math_utils.cpp` 的实现
4. 按 `Alt+←` 返回原来的位置

### 2. 查找函数的所有调用
1. 在函数名上按 `Shift+F12`
2. 在侧边栏查看所有调用该函数的位置
3. 点击任一结果跳转到该位置

### 3. 使用代码补全
1. 输入 `MathUtils::`
2. 按 `Ctrl+Space` 查看所有可用的静态方法
3. 使用方向键选择，按 `Enter` 插入
4. 按 `Ctrl+Shift+Space` 查看函数参数提示

### 4. 构建和运行
```bash
# 方式1：使用快捷键
Ctrl+Shift+B  # 构建项目

# 方式2：使用命令面板
Ctrl+Shift+P -> Tasks: Run Task -> CMake: Build

# 方式3：使用终端
Ctrl+`  # 打开终端
./build.sh  # 运行构建脚本
```

### 5. 调试程序
1. 在代码中点击行号左侧设置断点（红点）
2. 按 `F5` 启动调试
3. 选择 "Debug Math Utils Example"
4. 程序会在断点处暂停
5. 使用调试工具栏或快捷键控制执行：
   - `F10`: 单步跳过
   - `F11`: 单步进入
   - `Shift+F11`: 单步跳出
   - `F5`: 继续执行
6. 在左侧查看变量、调用堆栈等信息

### 6. 重构代码
假设你想重命名一个函数：
1. 将光标放在函数名上
2. 按 `F2`
3. 输入新名称
4. 按 `Enter`
5. 所有引用该函数的地方都会自动更新

## 💡 使用技巧

### IntelliSense 不工作？
1. 确保 `build/compile_commands.json` 存在
2. 重新加载窗口：`Ctrl+Shift+P` -> "Reload Window"
3. 检查是否安装了 C/C++ 扩展
4. 查看输出面板：`View -> Output` -> 选择 "C/C++"

### 如何添加新的源文件？
1. 在 `src/` 目录创建 `.cpp` 文件
2. 在 `include/robot_toolbox/` 创建对应的 `.h` 文件
3. CMake 会自动检测（使用了 `file(GLOB_RECURSE)`）
4. 重新运行构建：`Ctrl+Shift+B`

### 如何添加新的示例程序？
1. 在 `examples/` 目录创建新的 `.cpp` 文件
2. 编辑 `examples/CMakeLists.txt` 添加新的可执行文件
3. 可选：在 `.vscode/tasks.json` 和 `launch.json` 中添加对应的任务和调试配置
4. 重新运行 CMake：`cd build && cmake ..`

### 如何使用断言调试？
```cpp
#include <cassert>

void myFunction(double value) {
    assert(value > 0.0 && "Value must be positive");
    // ... 其他代码
}
```

### 如何查看编译警告和错误？
- 编译后，警告和错误会显示在：
  - 代码编辑器中（波浪下划线）
  - 问题面板（`Ctrl+Shift+M`）
  - 终端输出

## 📚 进阶功能

### 使用 CMake Tools 扩展
1. 底部状态栏可以：
   - 选择构建类型（Debug/Release）
   - 选择编译器
   - 快速构建/调试
2. 点击状态栏的图标即可使用

### 代码片段（Snippets）
创建 `.vscode/cpp.code-snippets` 文件来定义自定义代码片段

### 使用 Git 集成
- `Ctrl+Shift+G` 打开源代码管理
- 查看更改、提交、推送等

## 🔧 故障排除

| 问题 | 解决方案 |
|------|----------|
| 找不到头文件 | 检查 `c_cpp_properties.json` 中的 `includePath` |
| 代码补全不准确 | 删除 `build/` 目录，重新运行 CMake |
| 调试器无法启动 | 确保安装了 `gdb`：`sudo apt install gdb` |
| 符号跳转失败 | 确保项目已编译，且 `compile_commands.json` 存在 |

## 🎓 学习资源

- [VS Code C++ 文档](https://code.visualstudio.com/docs/languages/cpp)
- [CMake 文档](https://cmake.org/documentation/)
- [GDB 调试教程](https://www.gnu.org/software/gdb/documentation/)
