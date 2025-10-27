#!/bin/bash

# 合并静态库脚本
# 将 librobot_toolbox.a 和 libcontrolcan.a 合并成单个库

set -e

BUILD_DIR="build"
OUTPUT_DIR="release/robot_toolbox/lib"
TEMP_DIR="temp_merge"

echo "🔨 开始合并静态库..."

# 创建临时目录
rm -rf $TEMP_DIR
mkdir -p $TEMP_DIR/toolbox
mkdir -p $TEMP_DIR/controlcan

# 解压第一个库
cd $TEMP_DIR/toolbox
ar x ../../$BUILD_DIR/librobot_toolbox.a
cd ../..

# 解压第二个库
cd $TEMP_DIR/controlcan
ar x ../../third_party/lib/libcontrolcan.a
cd ../..

# 合并所有 .o 文件到新库
cd $TEMP_DIR
ar rcs librobot_toolbox_merged.a toolbox/*.o controlcan/*.o
cd ..

# 复制到输出目录
cp $TEMP_DIR/librobot_toolbox_merged.a $OUTPUT_DIR/

# 清理临时文件
rm -rf $TEMP_DIR

echo "✅ 合并完成！"
echo "📦 输出文件: $OUTPUT_DIR/librobot_toolbox_merged.a"
ls -lh $OUTPUT_DIR/librobot_toolbox_merged.a
