#!/bin/bash

echo "CTetris 编译脚本"
echo "================"

# 编译终端版本
echo "1. 编译终端版本..."
if gcc -o ctetris ctetris.c -lncurses; then
    echo "✅ 终端版本编译成功: ctetris"
else
    echo "❌ 终端版本编译失败"
    echo "请确保已安装 ncurses 开发库"
fi

echo ""

# 检查是否有 Emscripten
if command -v emcc &> /dev/null; then
    echo "2. 编译 WebAssembly 版本..."
    
    # 编译 WASM 版本
    if emcc ctetris.c \
        -o ctetris.js \
        -s EXPORTED_FUNCTIONS='["_init_game_wasm","_get_board","_get_current_piece_info","_move_left","_move_right","_move_down","_rotate_piece","_drop_piece_wasm","_get_score","_get_level","_get_lines","_is_game_over","_update_game","_malloc","_free"]' \
        -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
        -s ALLOW_MEMORY_GROWTH=1 \
        -s NO_EXIT_RUNTIME=1 \
        -O3; then
        echo "✅ WebAssembly 版本编译成功: ctetris.js, ctetris.wasm"
    else
        echo "❌ WebAssembly 版本编译失败"
    fi
else
    echo "2. 跳过 WebAssembly 编译 (未找到 emcc)"
    echo "   如需编译 WASM 版本，请安装 Emscripten SDK:"
    echo "   https://emscripten.org/docs/getting_started/downloads.html"
fi

echo ""
echo "编译完成!"
echo ""
echo "运行方法:"
echo "  终端版本: ./ctetris"
echo "  Web 版本: 在 HTTP 服务器中打开 index.html"