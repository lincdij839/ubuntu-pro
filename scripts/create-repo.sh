#!/bin/bash
set -e

echo "=== 创建 APT 仓库 ==="

REPO_DIR="${1:-/var/www/html/holysecure-repo}"
CODENAME="${2:-jammy}"

# 创建仓库目录结构
echo "创建仓库目录: $REPO_DIR"
sudo mkdir -p "$REPO_DIR/pool/main"
sudo mkdir -p "$REPO_DIR/dists/$CODENAME/main/binary-amd64"

# 复制 .deb 文件
echo "复制 .deb 文件..."
sudo cp ../*.deb "$REPO_DIR/pool/main/"

# 生成 Packages 文件
echo "生成 Packages 文件..."
cd "$REPO_DIR"
sudo dpkg-scanpackages pool/main /dev/null | gzip -9c | sudo tee dists/$CODENAME/main/binary-amd64/Packages.gz > /dev/null
sudo dpkg-scanpackages pool/main /dev/null | sudo tee dists/$CODENAME/main/binary-amd64/Packages > /dev/null

# 生成 Release 文件
echo "生成 Release 文件..."
cat > /tmp/Release << EOF
Origin: HolySecure
Label: HolySecure Repository
Suite: $CODENAME
Codename: $CODENAME
Architectures: amd64
Components: main
Description: HolySecure - Ubuntu Pro Alternative
Date: $(date -R)
EOF

cd "$REPO_DIR/dists/$CODENAME"
sudo cp /tmp/Release Release

# 生成校验和
echo "生成校验和..."
{
    echo "MD5Sum:"
    find main -type f -exec md5sum {} \; | sed 's|main/| |'
    echo "SHA1:"
    find main -type f -exec sha1sum {} \; | sed 's|main/| |'
    echo "SHA256:"
    find main -type f -exec sha256sum {} \; | sed 's|main/| |'
} | sudo tee -a Release > /dev/null

# 生成 GPG 签名（可选）
if command -v gpg > /dev/null; then
    echo "生成 GPG 签名..."
    sudo gpg --default-key holysecure@example.com -abs -o Release.gpg Release 2>/dev/null || true
    sudo gpg --default-key holysecure@example.com --clearsign -o InRelease Release 2>/dev/null || true
fi

echo ""
echo "=== 仓库创建完成！==="
echo ""
echo "仓库位置: $REPO_DIR"
echo ""
echo "添加仓库到系统："
echo "  echo 'deb [trusted=yes] file://$REPO_DIR $CODENAME main' | sudo tee /etc/apt/sources.list.d/holysecure.list"
echo "  sudo apt-get update"
echo ""
echo "安装 HolySecure："
echo "  sudo apt-get install holysecure"
echo ""
echo "如果使用 HTTP 服务器："
echo "  sudo apt-get install nginx"
echo "  echo 'deb [trusted=yes] http://your-server/holysecure-repo $CODENAME main' | sudo tee /etc/apt/sources.list.d/holysecure.list"
