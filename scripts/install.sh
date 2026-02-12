#!/bin/bash

set -e

echo "安装 HolySecure..."

# 检查 root 权限
if [ "$EUID" -ne 0 ]; then
    echo "请使用 root 权限运行此脚本"
    exit 1
fi

# 创建目录
mkdir -p /etc/holysecure/certs
mkdir -p /var/lib/holysecure
mkdir -p /var/log/holysecure

# 复制二进制文件
cp build/holysecure-server /usr/local/bin/
cp build/holysecure-agent /usr/local/bin/

# 设置权限
chmod 755 /usr/local/bin/holysecure-server
chmod 755 /usr/local/bin/holysecure-agent

# 创建 systemd 服务文件
cat > /etc/systemd/system/holysecure-agent.service << EOF
[Unit]
Description=HolySecure Agent
After=network.target

[Service]
Type=simple
ExecStart=/usr/local/bin/holysecure-agent
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF

# 重新加载 systemd
systemctl daemon-reload

echo "安装完成！"
echo "启动代理: systemctl start holysecure-agent"
echo "开机自启: systemctl enable holysecure-agent"
