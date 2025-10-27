# VS Code 配置说明

本目录包含了 VS Code 的项目配置文件，用于提供代码补全、函数跳转、调试等功能。

## 配置文件说明

### 1. `c_cpp_properties.json`
C/C++ IntelliSense 配置文件，用于：
- 设置头文件搜索路径
- 配置编译器路径
- 指定 C++ 标准（C++14）
- 启用代码补全和跳转功能

### 2. `settings.json`
工作区设置文件，包含：
- 文件关联配置
- C++ 编码风格设置
- CMake 自动配置
- 编辑器设置（Tab 大小等）

### 3. `tasks.json`
构建任务配置，包含以下任务：
- **CMake: Configure** - 配置 CMake 项目
- **CMake: Build** - 编译项目（默认构建任务，快捷键 `Ctrl+Shift+B`）
- **CMake: Clean** - 清理构建文件
- **Build and Run Math Utils Example** - 构建并运行数学工具示例
- **Build and Run Kinematics Example** - 构建并运行运动学示例
- **Build and Run Trajectory Example** - 构建并运行轨迹规划示例
- **Run Tests** - 运行测试（默认测试任务）

### 4. `launch.json`
调试配置文件，包含：
- **Debug Math Utils Example** - 调试数学工具示例
- **Debug Kinematics Example** - 调试运动学示例
- **Debug Trajectory Example** - 调试轨迹规划示例
- **Debug Test** - 调试测试程序

### 5. `extensions.json`
推荐的 VS Code 扩展：
- **C/C++** - C++ 语言支持
- **CMake Tools** - CMake 集成
- **CMake** - CMake 语法高亮
- **C/C++ Extension Pack** - C++ 扩展包

## 使用方法

### 代码补全和跳转
1. 打开项目后，VS Code 会自动读取配置
2. 将鼠标悬停在函数/类名上可查看定义
3. 按 `F12` 跳转到定义
4. 按 `Shift+F12` 查看所有引用
5. 按 `Ctrl+Space` 触发代码补全

### 构建项目
- 按 `Ctrl+Shift+B` 执行默认构建任务
- 或在命令面板（`Ctrl+Shift+P`）中选择 "Tasks: Run Task"

### 调试程序
1. 在代码中设置断点（点击行号左侧）
2. 按 `F5` 启动调试
3. 选择要调试的目标程序
4. 使用调试工具栏控制执行

### 运行测试
- 在命令面板中选择 "Tasks: Run Test Task"
- 或使用快捷键运行默认测试任务

## 注意事项

1. 首次打开项目时，需要先运行 CMake 配置生成 `compile_commands.json`
2. 如果代码补全不工作，尝试重新加载窗口（`Ctrl+Shift+P` -> "Reload Window"）
3. 确保已安装推荐的 VS Code 扩展
4. 调试功能需要安装 `gdb` 调试器：`sudo apt install gdb`

## 自定义配置

如果需要修改配置：
- 修改包含路径：编辑 `c_cpp_properties.json` 中的 `includePath`
- 添加编译选项：编辑主 CMakeLists.txt
- 添加新的任务：编辑 `tasks.json`
- 添加新的调试配置：编辑 `launch.json`
