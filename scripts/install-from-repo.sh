#!/bin/bash
set -e

echo "=== 从仓库安装 HolySecure ==="

REPO_URL="${1:-http://repo.holysecure.org/ubuntu}"
CODENAME="${2:-jammy}"

# 添加仓库
echo "添加 HolySecure 仓库..."
echo "deb [trusted=yes] $REPO_URL $CODENAME main" | sudo tee /etc/apt/sources.list.d/holysecure.list

# 更新包列表
echo "更新包列表..."
sudo apt-get update

# 安装 HolySecure
echo "安装 HolySecure..."
sudo apt-get install -y holysecure

echo ""
echo "=== 安装完成！==="
echo ""
echo "启动服务："
echo "  sudo systemctl start holysecure-agent"
echo "  sudo systemctl enable holysecure-agent"
echo ""
echo "查看状态："
echo "  sudo systemctl status holysecure-agent"
echo ""
echo "使用 CLI："
echo "  holysecure list"
echo "  holysecure search security"
echo "  holysecure run cve-scanner"
