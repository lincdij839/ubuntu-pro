#!/bin/bash
set -e

echo "=== HolySecure 全局环境配置 ==="

# 检查是否为 root
if [ "$EUID" -ne 0 ]; then 
    echo "请使用 sudo 运行此脚本"
    exit 1
fi

# 检测系统
if [ -f /etc/os-release ]; then
    . /etc/os-release
    OS=$ID
    VER=$VERSION_ID
else
    echo "无法检测操作系统"
    exit 1
fi

echo "检测到系统: $OS $VER"

# 安装依赖
echo ""
echo "=== 安装依赖包 ==="
apt-get update
apt-get install -y \
    build-essential \
    cmake \
    g++ \
    libssl-dev \
    pkg-config \
    git \
    curl \
    wget \
    python3 \
    python3-pip

echo ""
echo "=== 创建系统目录 ==="
mkdir -p /etc/holysecure/certs
mkdir -p /var/lib/holysecure
mkdir -p /var/log/holysecure
mkdir -p /usr/share/holysecure/data

echo ""
echo "=== 设置权限 ==="
chmod 755 /etc/holysecure
chmod 755 /var/lib/holysecure
chmod 755 /var/log/holysecure

echo ""
echo "=== 编译项目 ==="
cd "$(dirname "$0")/.."
mkdir -p build
cd build
cmake ..
make -j$(nproc)

echo ""
echo "=== 安装二进制文件 ==="
make install

# 创建符号链接
ln -sf /usr/local/bin/holysecure /usr/bin/holysecure 2>/dev/null || true
ln -sf /usr/local/bin/holysecure-agent /usr/bin/holysecure-agent 2>/dev/null || true
ln -sf /usr/local/bin/holysecure-server /usr/bin/holysecure-server 2>/dev/null || true

echo ""
echo "=== 配置 Bash 补全 ==="
cat > /etc/bash_completion.d/holysecure << 'EOF'
_holysecure_completion() {
    local cur prev opts
    COMPREPLY=()
    cur="${COMP_WORDS[COMP_CWORD]}"
    prev="${COMP_WORDS[COMP_CWORD-1]}"
    opts="list search run info categories help version"
    
    case "${prev}" in
        holysecure)
            COMPREPLY=( $(compgen -W "${opts}" -- ${cur}) )
            return 0
            ;;
        list)
            COMPREPLY=( $(compgen -W "security compliance monitoring network" -- ${cur}) )
            return 0
            ;;
        *)
            ;;
    esac
}
complete -F _holysecure_completion holysecure
EOF

echo ""
echo "=== 配置环境变量 ==="
cat > /etc/profile.d/holysecure.sh << 'EOF'
# HolySecure 环境变量
export HOLYSECURE_HOME=/usr/share/holysecure
export HOLYSECURE_DATA=/usr/share/holysecure/data
export HOLYSECURE_CONFIG=/etc/holysecure
export PATH=$PATH:/usr/local/bin
EOF

chmod +x /etc/profile.d/holysecure.sh

echo ""
echo "=== 创建默认配置 ==="
if [ ! -f /etc/holysecure/agent.conf ]; then
    cat > /etc/holysecure/agent.conf << 'EOF'
# HolySecure Agent 配置
server_address = "localhost:50051"
heartbeat_interval = 60
auto_apply_patches = false
enable_livepatch = true

# TLS 证书路径
client_cert = "/etc/holysecure/certs/client.crt"
client_key = "/etc/holysecure/certs/client.key"
ca_cert = "/etc/holysecure/certs/ca.crt"
EOF
fi

echo ""
echo "=== 安装 systemd 服务 ==="
cat > /etc/systemd/system/holysecure-agent.service << 'EOF'
[Unit]
Description=HolySecure Agent - Security and Patch Management
Documentation=https://github.com/holysecure/holysecure
After=network-online.target
Wants=network-online.target

[Service]
Type=simple
User=root
Group=root
ExecStart=/usr/bin/holysecure-agent
Restart=always
RestartSec=10
StandardOutput=journal
StandardError=journal

[Install]
WantedBy=multi-user.target
EOF

systemctl daemon-reload

echo ""
echo "=== 验证安装 ==="
which holysecure
holysecure --version 2>/dev/null || echo "holysecure 命令已安装"

echo ""
echo "=== 安装完成！==="
echo ""
echo "环境变量已配置，请重新登录或运行："
echo "  source /etc/profile.d/holysecure.sh"
echo ""
echo "使用方法："
echo "  holysecure list              # 列出所有工具"
echo "  holysecure search security   # 搜索工具"
echo "  holysecure run cve-scanner   # 运行工具"
echo ""
echo "启动代理服务："
echo "  sudo systemctl start holysecure-agent"
echo "  sudo systemctl enable holysecure-agent"
echo ""
echo "查看日志："
echo "  sudo journalctl -u holysecure-agent -f"
