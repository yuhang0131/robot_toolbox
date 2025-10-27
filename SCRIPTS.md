# 脚本使用说明

本项目提供了多个脚本，方便开发和发布。

## 📋 脚本列表

### 1. ⭐ `build_and_release.sh` - 一键编译发布（推荐）

**用途**: 编译项目、合并静态库、生成发布包

**使用方法**:
```bash
# 完整编译（首次或需要清理时）
./build_and_release.sh clean

# 增量编译（修改代码后）
./build_and_release.sh
```

**输出**:
- `build/` - 编译产物
- `release/robot_toolbox/` - 发布包

**功能**:
1. ✅ 编译项目（CMake + Make）
2. ✅ 合并静态库（librobot_toolbox.a + libcontrolcan.a）
3. ✅ 生成发布包目录结构
4. ✅ 复制库文件和头文件
5. ✅ 修正头文件包含路径
6. ✅ 生成完整文档（README, VERSION, CMakeLists 模板）
7. ✅ 显示统计信息

**优势**:
- 🚀 一个命令完成所有步骤
- 🎨 彩色输出，清晰易读
- ✨ 自动化程度高，减少人为错误
- 🔍 详细的进度反馈

---

### 2. `make_release.sh` - 生成发布包（旧版）

**用途**: 从已编译的库生成发布包（不包含编译步骤）

**使用方法**:
```bash
# 需要先手动编译
mkdir build && cd build && cmake .. && make && cd ..

# 然后生成发布包
./make_release.sh
```

**状态**: ⚠️ 已被 `build_and_release.sh` 替代，保留供参考

---

### 3. `merge_static_libs.sh` - 合并静态库（旧版）

**用途**: 手动合并两个静态库

**使用方法**:
```bash
./merge_static_libs.sh
```

**状态**: ⚠️ 已被 `build_and_release.sh` 整合，保留供参考

---

## 🎯 推荐使用流程

### 场景 1: 开发过程中

```bash
# 修改源代码
vim src/zlg_can.cpp

# 重新编译发布
./build_and_release.sh

# 查看结果
ls -lh release/robot_toolbox/lib/
```

### 场景 2: 首次设置

```bash
# 克隆项目
git clone <repo-url>
cd robot_toolbox

# 安装依赖
sudo apt install build-essential cmake libusb-dev

# 编译发布
./build_and_release.sh clean
```

### 场景 3: 发布新版本

```bash
# 修改版本号
vim build_and_release.sh  # 修改 VERSION="v1.0.1"

# 编译发布
./build_and_release.sh clean

# 提交到 Git
git add release/
git commit -m "Release v1.0.1"
git tag v1.0.1
git push --tags
```

### 场景 4: 打包分发

```bash
# 生成发布包
./build_and_release.sh

# 创建 tar.gz
tar -czf robot_toolbox-v1.0.0.tar.gz -C release robot_toolbox

# 分发给其他开发者
scp robot_toolbox-v1.0.0.tar.gz user@host:/path/
```

## 📊 脚本对比

| 特性 | build_and_release.sh | make_release.sh | merge_static_libs.sh |
|------|---------------------|-----------------|----------------------|
| 编译项目 | ✅ 自动 | ❌ 需手动 | ❌ 需手动 |
| 合并库 | ✅ 自动 | ✅ 自动 | ✅ 手动 |
| 生成文档 | ✅ 完整 | ✅ 完整 | ❌ 无 |
| 彩色输出 | ✅ | ❌ | ❌ |
| 进度反馈 | ✅ 详细 | ✅ 基本 | ✅ 基本 |
| 推荐使用 | ⭐⭐⭐⭐⭐ | ⭐⭐ | ⭐ |

## 🔧 自定义配置

### 修改版本号

编辑 `build_and_release.sh`:
```bash
VERSION="v1.0.0"  # 改为你的版本号
```

### 修改输出目录

编辑 `build_and_release.sh`:
```bash
RELEASE_BASE="release"  # 改为你的输出目录
RELEASE_DIR="$RELEASE_BASE/robot_toolbox"
```

### 静默模式

如需减少输出，可以重定向标准输出：
```bash
./build_and_release.sh > build.log 2>&1
```

## ❓ 常见问题

### Q: 为什么有多个脚本？

A: `build_and_release.sh` 是整合后的一键脚本，其他脚本是早期版本，保留供参考和特殊场景使用。

### Q: 修改代码后必须用 clean 吗？

A: 不需要。增量编译更快：
```bash
# 快速增量编译
./build_and_release.sh

# 只有在遇到奇怪问题时才需要清理
./build_and_release.sh clean
```

### Q: 如何验证发布包？

A: 脚本会显示库文件路径，可以手动检查：
```bash
# 查看库符号
nm -C release/robot_toolbox/lib/librobot_toolbox.a | less

# 查看文件列表
find release/robot_toolbox -type f
```

### Q: 脚本执行失败怎么办？

A: 检查错误信息，常见原因：
1. 依赖未安装：`sudo apt install build-essential cmake libusb-dev`
2. 权限问题：`chmod +x build_and_release.sh`
3. 目录问题：确保在项目根目录执行

### Q: 可以并行编译吗？

A: 已经自动使用所有 CPU 核心：
```bash
make -j$(nproc)  # 脚本中已包含
```

## 📚 相关文档

- [`README.md`](README.md) - 项目总览
- [`QUICK_START.md`](QUICK_START.md) - 快速开始指南
- [`DEPLOYMENT.md`](DEPLOYMENT.md) - 部署说明
- [`release/robot_toolbox/README.md`](release/robot_toolbox/README.md) - 发布包使用文档

---

**总结**: 使用 `./build_and_release.sh` 就对了！🚀
