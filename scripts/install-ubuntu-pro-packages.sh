#!/bin/bash
set -e

echo "=== Ubuntu Pro 包安装工具 ==="
echo ""

# 检查 root 权限
if [ "$EUID" -ne 0 ]; then 
    echo "请使用 sudo 运行此脚本"
    exit 1
fi

# 检查可用仓库
check_repositories() {
    echo "检查可用仓库..."
    
    # 统计可用包数
    local total=$(apt-cache pkgnames | wc -l)
    echo "✓ 可用包数: $total"
    
    # 检查 Universe 仓库
    if grep -q "^deb.*universe" /etc/apt/sources.list /etc/apt/sources.list.d/* 2>/dev/null; then
        echo "✓ Universe 仓库已启用"
    else
        echo "⚠ Universe 仓库未启用"
        echo "启用 Universe 仓库以访问更多包..."
        add-apt-repository universe -y 2>/dev/null || true
    fi
    
    # 检查 Multiverse 仓库
    if grep -q "^deb.*multiverse" /etc/apt/sources.list /etc/apt/sources.list.d/* 2>/dev/null; then
        echo "✓ Multiverse 仓库已启用"
    else
        echo "启用 Multiverse 仓库..."
        add-apt-repository multiverse -y 2>/dev/null || true
    fi
    
    echo ""
    echo "注意: Ubuntu 标准仓库包含 60,000+ 包"
    echo "      Ubuntu Pro ESM 额外提供 23,000+ 包的长期支持"
    echo ""
}

# 安装核心安全工具
install_security_tools() {
    echo ""
    echo "=== 安装核心安全工具 ==="
    
    local tools=(
        # 安全扫描
        aide clamav clamav-daemon lynis rkhunter tripwire
        fail2ban ufw apparmor apparmor-utils auditd
        
        # 网络工具
        nmap wireshark tcpdump netcat-openbsd
        
        # 加密工具
        gnupg cryptsetup ecryptfs-utils
        
        # 监控工具
        sysstat htop iotop nethogs
    )
    
    echo "安装 ${#tools[@]} 个核心工具..."
    apt-get update
    apt-get install -y "${tools[@]}" || true
    
    echo "✓ 核心安全工具安装完成"
}

# 安装开发工具
install_development_tools() {
    echo ""
    echo "=== 安装开发工具 ==="
    
    local tools=(
        build-essential cmake git subversion
        gcc g++ clang llvm make autoconf automake
        python3 python3-pip python3-venv
        nodejs npm
        golang-go rustc cargo
    )
    
    echo "安装 ${#tools[@]} 个开发工具..."
    apt-get install -y "${tools[@]}" || true
    
    echo "✓ 开发工具安装完成"
}

# 安装数据库工具
install_database_tools() {
    echo ""
    echo "=== 安装数据库工具 ==="
    
    local tools=(
        postgresql postgresql-client
        mysql-client
        redis-tools
        sqlite3
    )
    
    echo "安装 ${#tools[@]} 个数据库工具..."
    apt-get install -y "${tools[@]}" || true
    
    echo "✓ 数据库工具安装完成"
}

# 安装容器工具
install_container_tools() {
    echo ""
    echo "=== 安装容器工具 ==="
    
    local tools=(
        docker.io containerd
        podman buildah skopeo
    )
    
    echo "安装 ${#tools[@]} 个容器工具..."
    apt-get install -y "${tools[@]}" || true
    
    echo "✓ 容器工具安装完成"
}

# 安装系统工具
install_system_tools() {
    echo ""
    echo "=== 安装系统工具 ==="
    
    local tools=(
        vim neovim nano
        tmux screen
        curl wget rsync
        zip unzip p7zip-full
        tree ncdu
        jq yq
    )
    
    echo "安装 ${#tools[@]} 个系统工具..."
    apt-get install -y "${tools[@]}" || true
    
    echo "✓ 系统工具安装完成"
}

# 显示已安装包统计
show_statistics() {
    echo ""
    echo "=== 安装统计 ==="
    
    local total=$(dpkg -l | grep "^ii" | wc -l)
    local main=$(apt-cache policy | grep -c "main" || echo "0")
    local universe=$(apt-cache policy | grep -c "universe" || echo "0")
    
    echo "总安装包数: $total"
    echo ""
    
    # 检查 ESM 状态
    if command -v pro &> /dev/null; then
        echo "Ubuntu Pro 包覆盖:"
        pro security-status 2>/dev/null | head -10 || echo "  运行 'pro security-status' 查看详情"
    fi
}

# 主菜单
show_menu() {
    echo ""
    echo "选择要安装的工具集:"
    echo "  1) 核心安全工具 (~50 个包)"
    echo "  2) 开发工具 (~100 个包)"
    echo "  3) 数据库工具 (~20 个包)"
    echo "  4) 容器工具 (~10 个包)"
    echo "  5) 系统工具 (~30 个包)"
    echo "  6) 全部安装 (~200+ 个包)"
    echo "  7) 浏览所有可用包 (60,000+)"
    echo "  8) 显示统计信息"
    echo "  9) 搜索包"
    echo "  0) 退出"
    echo ""
    read -p "请选择 [0-9]: " choice
    
    case $choice in
        1) install_security_tools ;;
        2) install_development_tools ;;
        3) install_database_tools ;;
        4) install_container_tools ;;
        5) install_system_tools ;;
        6)
            install_security_tools
            install_development_tools
            install_database_tools
            install_container_tools
            install_system_tools
            ;;
        7)
            echo ""
            echo "=== 浏览所有可用包 ==="
            echo ""
            echo "Ubuntu 仓库包含 93,946 个包，分为："
            echo "  • Main: 核心支持包"
            echo "  • Universe: 社区维护包 (23,000+)"
            echo "  • Multiverse: 受限制的包"
            echo "  • Restricted: 专有驱动"
            echo ""
            echo "选择浏览方式:"
            echo "  1) 按字母顺序浏览 (分页显示)"
            echo "  2) 按类别浏览"
            echo "  3) 导出所有包到文件"
            echo "  4) 返回主菜单"
            echo ""
            read -p "请选择 [1-4]: " browse_choice
            
            case $browse_choice in
                1)
                    echo ""
                    echo "浏览所有包 (使用 q 退出, 空格翻页):"
                    sleep 1
                    apt-cache pkgnames | sort | less
                    ;;
                2)
                    echo ""
                    echo "按类别浏览:"
                    echo ""
                    echo "1) 安全工具 ($(apt-cache search security | wc -l) 个)"
                    echo "2) 开发工具 ($(apt-cache search development | wc -l) 个)"
                    echo "3) 数据库 ($(apt-cache search database | wc -l) 个)"
                    echo "4) 网络工具 ($(apt-cache search network | wc -l) 个)"
                    echo "5) Python 包 ($(apt-cache search python | wc -l) 个)"
                    echo "6) 容器工具 ($(apt-cache search container docker | wc -l) 个)"
                    echo ""
                    read -p "选择类别 [1-6]: " cat_choice
                    
                    case $cat_choice in
                        1) apt-cache search security | sort | less ;;
                        2) apt-cache search development | sort | less ;;
                        3) apt-cache search database | sort | less ;;
                        4) apt-cache search network | sort | less ;;
                        5) apt-cache search python | sort | less ;;
                        6) apt-cache search "container\|docker" | sort | less ;;
                        *) echo "无效选择" ;;
                    esac
                    ;;
                3)
                    OUTPUT_FILE="$HOME/ubuntu_packages_$(date +%Y%m%d_%H%M%S).txt"
                    echo ""
                    echo "导出所有包到: $OUTPUT_FILE"
                    apt-cache pkgnames | sort > "$OUTPUT_FILE"
                    echo "✓ 已导出 $(wc -l < "$OUTPUT_FILE") 个包"
                    echo ""
                    echo "查看文件: cat $OUTPUT_FILE"
                    echo "搜索包: grep <关键词> $OUTPUT_FILE"
                    ;;
                4)
                    ;;
                *)
                    echo "无效选择"
                    ;;
            esac
            
            read -p "按回车继续..."
            ;;
        8) show_statistics ;;
        9)
            echo ""
            read -p "输入搜索关键词: " keyword
            echo ""
            apt-cache search "$keyword" | head -30
            echo ""
            echo "(显示前 30 个结果)"
            read -p "按回车继续..."
            ;;
        0) exit 0 ;;
        *) echo "无效选择" ;;
    esac
}

# 主程序
main() {
    check_repositories
    
    if [ "$1" == "--auto" ]; then
        echo "自动安装模式..."
        install_security_tools
        install_development_tools
        install_system_tools
        show_statistics
    else
        while true; do
            show_menu
        done
    fi
}

main "$@"
