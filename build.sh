#!/bin/bash

# 构建脚本

# 创建构建目录
mkdir -p build
cd build

# 运行CMake配置
cmake ..

# 编译
make -j$(nproc)

# 可选：运行测试
# make test

echo "Build completed!"
echo "Static library: build/lib/librobot_toolbox.a"
echo "Shared library: build/lib/librobot_toolbox.so"
