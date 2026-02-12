# HolySecure Makefile

.PHONY: all build install clean test help setup

all: build

help:
	@echo "HolySecure 构建系统"
	@echo ""
	@echo "可用目标:"
	@echo "  make build          - 编译项目"
	@echo "  make install        - 安装到系统"
	@echo "  make setup          - 配置全局环境"
	@echo "  make deb            - 构建 Debian 包"
	@echo "  make clean          - 清理构建文件"
	@echo "  make test           - 运行测试"
	@echo "  make help           - 显示此帮助"

build:
	@echo "=== 编译 HolySecure ==="
	mkdir -p build
	cd build && cmake .. && make -j$$(nproc)

install: build
	@echo "=== 安装 HolySecure ==="
	cd build && sudo make install

setup:
	@echo "=== 配置全局环境 ==="
	sudo bash scripts/setup-environment.sh

deb:
	@echo "=== 构建 Debian 包 ==="
	bash scripts/build-deb.sh

clean:
	@echo "=== 清理构建文件 ==="
	rm -rf build
	rm -f ../*.deb
	rm -rf debian/tmp debian/.debhelper

test:
	@echo "=== 运行测试 ==="
	cd build && ctest

run-agent:
	@echo "=== 运行代理 ==="
	sudo ./build/holysecure-agent

run-server:
	@echo "=== 运行服务器 ==="
	sudo ./build/holysecure-server

run-cli:
	@echo "=== 运行 CLI ==="
	./build/holysecure list
