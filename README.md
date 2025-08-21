# CTetris - 彩色终端俄罗斯方块

一个用 C 语言编写的彩色终端俄罗斯方块游戏，使用 ncurses 库实现。

## 特性

- 🎨 **彩色显示** - 每种方块类型都有独特的颜色
- 🎮 **流畅操作** - 支持方向键控制和快速下落
- 📊 **计分系统** - 实时显示分数、等级和消除行数
- 🔄 **自动加速** - 随着等级提升，方块下落速度加快
- 💻 **跨平台兼容** - 支持 macOS、Linux 等 Unix 系统

## 方块类型与颜色

| 方块 | 形状 | 颜色 |
|------|------|------|
| I | 直线 | 青色 |
| O | 正方形 | 黄色 |
| T | T形 | 紫色 |
| S | S形 | 绿色 |
| Z | Z形 | 红色 |
| J | J形 | 蓝色 |
| L | L形 | 白色 |

## 编译要求

- GCC 编译器
- ncurses 开发库

### macOS 安装依赖
```bash
# 使用 Homebrew
brew install ncurses

# 或使用 MacPorts
sudo port install ncurses
```

### Ubuntu/Debian 安装依赖
```bash
sudo apt-get install libncurses5-dev libncursesw5-dev
```

### CentOS/RHEL 安装依赖
```bash
sudo yum install ncurses-devel
# 或 (CentOS 8+)
sudo dnf install ncurses-devel
```

## 编译与运行

### 终端版本

```bash
# 编译
gcc -o ctetris ctetris.c -lncurses
# 或使用 Makefile
make terminal

# 运行
./ctetris
```

### WebAssembly 版本

```bash
# 安装 Emscripten SDK (首次使用)
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh

# 编译为 WebAssembly
make wasm
# 或直接运行脚本
./build.sh

# 启动本地服务器并运行
make serve
# 然后在浏览器中打开 http://localhost:8000
```

## 游戏操作

| 按键 | 功能 |
|------|------|
| ← → | 左右移动 |
| ↓ | 加速下落 |
| ↑ | 旋转方块 |
| 空格 | 瞬间下落 |
| Q | 退出游戏 |

## 游戏规则

1. **消除行数**: 当一行完全填满时会被消除
2. **计分规则**: 
   - 单行消除: 100 × 等级
   - 多行消除: (消除行数)² × 100 × 等级
3. **等级提升**: 每消除 10 行提升一个等级
4. **速度加快**: 等级越高，方块下落速度越快
5. **游戏结束**: 新方块无法放置时游戏结束

## 技术特点

### 统一代码库
- 使用条件编译支持两种版本
- 终端版本：使用 ncurses 库，支持彩色显示
- Web 版本：编译为 WebAssembly，在浏览器中运行
- 相同的游戏逻辑，不同的渲染方式

### 终端版本特性
- 使用 ncurses 库实现终端图形界面
- 支持颜色显示，自动检测终端颜色支持
- 非阻塞输入处理，保证游戏流畅性

### Web 版本特性
- 编译为 WebAssembly，性能接近原生
- 使用 HTML5 和 JavaScript 渲染
- 支持现代浏览器，无需安装额外软件
- 响应式设计，适配不同屏幕尺寸

## 兼容性说明

- **颜色支持**: 自动检测终端颜色支持，不支持时回退到字符显示
- **字符显示**: 使用标准 ASCII 字符，避免 Unicode 兼容性问题
- **终端要求**: 建议使用支持颜色的现代终端（如 iTerm2、Terminal.app、GNOME Terminal 等）

## 故障排除

### 编译错误
如果遇到 ncurses 相关的编译错误，请确保已安装开发库：
```bash
# 检查 ncurses 是否安装
pkg-config --cflags --libs ncurses
```

### 显示问题
如果游戏显示异常：
1. 确保终端窗口足够大（至少 25×80 字符）
2. 检查终端是否支持颜色显示
3. 尝试调整终端字体设置

### 控制问题
如果方向键不响应：
1. 确保终端支持方向键
2. 尝试使用 WASD 键作为替代（需要修改代码）

## 开发信息

- **语言**: C
- **图形库**: ncurses
- **编译器**: GCC
- **平台**: Unix/Linux/macOS

## 许可证

本项目采用 MIT 许可证，详见 LICENSE 文件。

## 贡献

欢迎提交 Issue 和 Pull Request 来改进这个项目！

---

享受游戏吧！🎮