# Makefile for CTetris

# 默认目标
.PHONY: all clean terminal wasm serve help

all: terminal

# 编译终端版本
terminal: ctetris

ctetris: ctetris.c
	gcc -o ctetris ctetris.c -lncurses

# 编译 WebAssembly 版本
wasm: tetris_simple.js

# 简化版本 (推荐)
tetris_simple.js: tetris_simple.c
	@if ! command -v emcc >/dev/null 2>&1; then \
		echo "错误: 未找到 emcc 命令"; \
		echo "请先安装 Emscripten SDK"; \
		echo "参考: https://emscripten.org/docs/getting_started/downloads.html"; \
		exit 1; \
	fi
	emcc tetris_simple.c \
		-o tetris_simple.js \
		-s EXPORTED_FUNCTIONS='["_init_game","_get_cell","_get_current_x","_get_current_y","_get_current_type","_get_current_rotation","_get_score","_get_level","_get_lines","_is_game_over","_move_left","_move_right","_move_down","_rotate_piece","_drop_piece","_update_game","_get_piece_block"]' \
		-s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
		-s ALLOW_MEMORY_GROWTH=1 \
		-s NO_EXIT_RUNTIME=1 \
		-O3
	@echo "✅ WebAssembly 简化版本编译完成!"

# 原版本 (可能有问题)
ctetris.js: ctetris.c
	@if ! command -v emcc >/dev/null 2>&1; then \
		echo "错误: 未找到 emcc 命令"; \
		echo "请先安装 Emscripten SDK"; \
		echo "参考: https://emscripten.org/docs/getting_started/downloads.html"; \
		exit 1; \
	fi
	emcc ctetris.c \
		-o ctetris.js \
		-s EXPORTED_FUNCTIONS='["_init_game_wasm","_get_board","_get_current_piece_info","_move_left","_move_right","_move_down","_rotate_piece","_drop_piece_wasm","_get_score","_get_level","_get_lines","_is_game_over","_update_game","_malloc","_free"]' \
		-s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
		-s ALLOW_MEMORY_GROWTH=1 \
		-s NO_EXIT_RUNTIME=1 \
		-O3
	@echo "✅ WebAssembly 编译完成!"

# 启动本地服务器运行 Web 版本
serve: wasm
	@echo "🚀 启动本地服务器..."
	@if command -v python3 >/dev/null 2>&1; then \
		echo "在浏览器中打开: http://localhost:8000"; \
		python3 -m http.server 8000; \
	elif command -v python >/dev/null 2>&1; then \
		echo "在浏览器中打开: http://localhost:8000"; \
		python -m http.server 8000; \
	else \
		echo "错误: 未找到 Python，无法启动服务器"; \
		echo "请手动启动 HTTP 服务器或安装 Python"; \
		exit 1; \
	fi

# 清理编译产物
clean:
	rm -f ctetris ctetris.js ctetris.wasm tetris_simple.js tetris_simple.wasm

# 显示帮助信息
help:
	@echo "CTetris 编译选项:"
	@echo ""
	@echo "  make terminal  - 编译终端版本 (默认)"
	@echo "  make wasm      - 编译 WebAssembly 版本"
	@echo "  make serve     - 编译并启动 Web 服务器"
	@echo "  make clean     - 清理编译产物"
	@echo "  make help      - 显示此帮助信息"
	@echo ""
	@echo "运行方法:"
	@echo "  终端版本: ./ctetris"
	@echo "  Web 版本: make serve 然后打开浏览器"