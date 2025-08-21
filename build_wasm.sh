#!/bin/bash

# 检查是否安装了 Emscripten
if ! command -v emcc &> /dev/null; then
    echo "错误: 未找到 emcc 命令"
    echo "请先安装 Emscripten SDK:"
    echo "1. git clone https://github.com/emscripten-core/emsdk.git"
    echo "2. cd emsdk"
    echo "3. ./emsdk install latest"
    echo "4. ./emsdk activate latest"
    echo "5. source ./emsdk_env.sh"
    exit 1
fi

echo "正在编译 C 代码为 WebAssembly..."

# 编译为 WebAssembly
emcc ctetris_web.c \
    -o ctetris.wasm \
    -s EXPORTED_FUNCTIONS='["_malloc", "_free"]' \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s NO_EXIT_RUNTIME=1 \
    -s STANDALONE_WASM=1 \
    -O3

if [ $? -eq 0 ]; then
    echo "✅ 编译成功!"
    echo "📁 生成的文件:"
    echo "   - ctetris.wasm (WebAssembly 模块)"
    echo "   - index.html (游戏页面)"
    echo ""
    echo "🚀 运行方法:"
    echo "   1. 启动本地服务器:"
    echo "      python3 -m http.server 8000"
    echo "      或者"
    echo "      npx serve ."
    echo ""
    echo "   2. 在浏览器中打开:"
    echo "      http://localhost:8000"
else
    echo "❌ 编译失败"
    exit 1
fi