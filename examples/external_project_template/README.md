# 外部项目使用示例

这是一个完整的示例，展示如何在外部项目中使用 robot_toolbox 库。

## 目录结构

```
external_project/
├── CMakeLists.txt      # CMake 配置文件
├── main.cpp            # 主程序
└── README.md           # 说明文档
```

## 使用方法

### 方式 1: 直接引用 robot_toolbox 源码目录

```bash
# 1. 确保 robot_toolbox 已编译
cd /home/yuhang/Code/robot_toolbox
./build.sh

# 2. 复制此示例到其他位置
cp -r examples/external_project_template /tmp/my_project
cd /tmp/my_project

# 3. 修改 CMakeLists.txt 中的路径
# 将 ROBOT_TOOLBOX_ROOT 改为你的 robot_toolbox 路径

# 4. 编译运行
mkdir build && cd build
cmake ..
make
./my_robot_app
```

### 方式 2: 使用已安装的库

```bash
# 1. 安装 robot_toolbox
cd /home/yuhang/Code/robot_toolbox/build
sudo make install

# 2. 使用系统路径编译
cd /tmp/my_project
mkdir build && cd build
cmake -DUSE_INSTALLED=ON ..
make
./my_robot_app
```

## 注意事项

1. 如果使用 ZLG CAN 功能，需要：
   - 安装 `libusb-dev`
   - 添加 `-no-pie` 编译选项

2. 链接时需要包含：
   - `robot_toolbox` 库
   - `usb` 库（如果使用 ZLG CAN）
   - `pthread` 库

3. 头文件路径：
   - robot_toolbox: `include/robot_toolbox/`
   - 第三方库: `third_party/include/`
