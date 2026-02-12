#!/bin/bash
set -e

echo "=== 构建 HolySecure Debian 包 ==="

# 检查依赖
echo "检查构建依赖..."
sudo apt-get update
sudo apt-get install -y \
    debhelper \
    devscripts \
    build-essential \
    cmake \
    g++ \
    libssl-dev \
    libpq-dev \
    libhiredis-dev \
    libjsoncpp-dev \
    pkg-config \
    systemd

# 清理旧的构建
echo "清理旧的构建文件..."
rm -rf debian/tmp
rm -rf debian/.debhelper
rm -f debian/files
rm -f debian/*.substvars
rm -f debian/*.debhelper.log

# 构建包
echo "开始构建..."
dpkg-buildpackage -us -uc -b

echo ""
echo "=== 构建完成！==="
echo ""
echo "生成的包文件："
ls -lh ../*.deb

echo ""
echo "安装包："
echo "  sudo dpkg -i ../holysecure_*.deb"
echo "  sudo apt-get install -f  # 修复依赖"
echo ""
echo "或者安装特定组件："
echo "  sudo dpkg -i ../holysecure-agent_*.deb"
echo "  sudo dpkg -i ../holysecure-cli_*.deb"
