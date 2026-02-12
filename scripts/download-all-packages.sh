#!/bin/bash

# HolySecure - 下载所有 Ubuntu 包到虚拟环境
# 警告: 这将下载 93,946 个包，需要大量磁盘空间（约 100GB+）

set -e

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# 虚拟环境路径
VENV_PATH="${HOME}/.holysecure/venv/default"
DOWNLOAD_DIR="${HOME}/.holysecure/downloads"
LOG_FILE="${HOME}/.holysecure/download.log"

echo -e "${GREEN}=== HolySecure 包下载器 ===${NC}"
echo
echo "目标虚拟环境: ${VENV_PATH}"
echo "下载目录: ${DOWNLOAD_DIR}"
echo "日志文件: ${LOG_FILE}"
echo

# 创建目录
mkdir -p "${VENV_PATH}"/{bin,lib,share,etc,var/lib/dpkg,usr/bin,usr/lib}
mkdir -p "${DOWNLOAD_DIR}"

# 获取所有包列表
echo -e "${YELLOW}获取包列表...${NC}"
TOTAL_PACKAGES=$(apt-cache pkgnames | wc -l)
echo "总包数: ${TOTAL_PACKAGES}"
echo

# 询问用户确认
echo -e "${RED}警告: 这将下载 ${TOTAL_PACKAGES} 个包${NC}"
echo "预计需要磁盘空间: 100GB+"
echo "预计下载时间: 数小时到数天（取决于网络速度）"
echo
read -p "确认继续? (yes/no): " CONFIRM

if [ "$CONFIRM" != "yes" ]; then
    echo "取消下载"
    exit 0
fi

# 选择下载模式
echo
echo "下载模式:"
echo "1) 完整下载 (93,946 个包)"
echo "2) 核心包 (约 1,000 个常用包)"
echo "3) 安全工具 (约 800 个安全相关包)"
echo "4) 开发工具 (约 2,000 个开发包)"
echo "5) 自定义类别"
read -p "选择模式 (1-5): " MODE

case $MODE in
    1)
        echo "开始完整下载..."
        PACKAGE_LIST=$(apt-cache pkgnames)
        ;;
    2)
        echo "下载核心包..."
        PACKAGE_LIST=$(apt-cache pkgnames | grep -E "^(python|git|curl|wget|vim|gcc|make|cmake|docker|nginx|apache|mysql|postgresql|redis)" | head -1000)
        ;;
    3)
        echo "下载安全工具..."
        PACKAGE_LIST=$(apt-cache search security | cut -d' ' -f1)
        ;;
    4)
        echo "下载开发工具..."
        PACKAGE_LIST=$(apt-cache search development | cut -d' ' -f1)
        PACKAGE_LIST+=" $(apt-cache pkgnames | grep -E '^(python|node|go|rust|java|php|ruby)')"
        ;;
    5)
        read -p "输入搜索关键词: " KEYWORD
        PACKAGE_LIST=$(apt-cache search "$KEYWORD" | cut -d' ' -f1)
        ;;
    *)
        echo "无效选择"
        exit 1
        ;;
esac

# 统计包数量
PACKAGE_COUNT=$(echo "$PACKAGE_LIST" | wc -l)
echo "将下载 ${PACKAGE_COUNT} 个包"
echo

# 开始下载
DOWNLOADED=0
FAILED=0
SKIPPED=0

echo "开始下载..." | tee -a "${LOG_FILE}"
echo "开始时间: $(date)" | tee -a "${LOG_FILE}"
echo

for PACKAGE in $PACKAGE_LIST; do
    DOWNLOADED=$((DOWNLOADED + 1))
    PROGRESS=$((DOWNLOADED * 100 / PACKAGE_COUNT))
    
    echo -ne "\r[${PROGRESS}%] 下载: ${PACKAGE} (${DOWNLOADED}/${PACKAGE_COUNT})                    "
    
    # 检查是否已下载
    if [ -d "${VENV_PATH}/usr/bin" ] && [ -n "$(find ${VENV_PATH}/usr/bin -name "*${PACKAGE}*" 2>/dev/null)" ]; then
        SKIPPED=$((SKIPPED + 1))
        continue
    fi
    
    # 下载并解压
    cd "${DOWNLOAD_DIR}"
    if apt-get download "${PACKAGE}" >> "${LOG_FILE}" 2>&1; then
        # 解压所有下载的 deb 文件
        for DEB in ${PACKAGE}*.deb; do
            if [ -f "$DEB" ]; then
                dpkg-deb -x "$DEB" "${VENV_PATH}" >> "${LOG_FILE}" 2>&1
                rm -f "$DEB"
            fi
        done
    else
        FAILED=$((FAILED + 1))
        echo "[FAILED] ${PACKAGE}" >> "${LOG_FILE}"
    fi
    
    # 每 100 个包显示一次进度
    if [ $((DOWNLOADED % 100)) -eq 0 ]; then
        echo
        echo "进度: ${DOWNLOADED}/${PACKAGE_COUNT} (成功: $((DOWNLOADED - FAILED - SKIPPED)), 失败: ${FAILED}, 跳过: ${SKIPPED})"
    fi
done

echo
echo
echo -e "${GREEN}=== 下载完成 ===${NC}"
echo "总计: ${PACKAGE_COUNT}"
echo "成功: $((DOWNLOADED - FAILED - SKIPPED))"
echo "失败: ${FAILED}"
echo "跳过: ${SKIPPED}"
echo "结束时间: $(date)"
echo
echo "虚拟环境路径: ${VENV_PATH}"
echo "已安装工具数: $(ls -1 ${VENV_PATH}/usr/bin 2>/dev/null | wc -l)"
echo
echo "使用方法:"
echo "  holysecure run <tool-name>"
echo "  holysecure venv list"
