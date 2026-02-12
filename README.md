# HolySecure - 企业级 Ubuntu 包管理器

一个命令，访问 93,946 个 Ubuntu 包。无需复杂配置，开箱即用。

## 🚀 快速开始

### 安装

```bash
sudo apt install holysecure
```

### 使用

```bash
# 运行任何工具（自动处理）
holysecure run docker --version
holysecure run python3 --version
holysecure run nmap -sV localhost

# 搜索包
holysecure search docker
holysecure search security

# 列出所有包
holysecure list
```

就这么简单！

## 💡 核心特性

- ✅ **93,946 个包**: 访问所有 Ubuntu 仓库包
- ✅ **零配置**: 安装即用，无需设置
- ✅ **自动管理**: 自动下载、运行、清理
- ✅ **虚拟环境**: 隔离运行，不影响系统
- ✅ **按需使用**: 只下载需要的包

## 📦 工作原理

HolySecure 作为 Ubuntu 包管理器的前端：

1. 你运行 `holysecure run <tool>`
2. HolySecure 检查工具是否可用
3. 如果没有，自动从 apt 获取
4. 在隔离环境中运行
5. 完成后自动清理（可选）

## 🎯 使用场景

### 安全扫描

```bash
holysecure run nmap -sV target.com
holysecure run lynis audit system
holysecure run clamav /home
```

### 开发工具

```bash
holysecure run python3 script.py
holysecure run node app.js
holysecure run go build
```

### 容器工具

```bash
holysecure run docker ps
holysecure run podman images
holysecure run kubectl get pods
```

### 数据库

```bash
holysecure run mysql -u root
holysecure run psql -U postgres
holysecure run redis-cli
```

## � 命令参考

### 基本命令

```bash
holysecure run <tool> [args...]     # 运行工具
holysecure search <keyword>         # 搜索包
holysecure list                     # 列出所有包
holysecure info <tool>              # 查看工具信息
```

### 包管理

```bash
holysecure packages search <keyword>  # 搜索包
holysecure packages list              # 包统计
holysecure packages list --all        # 列出所有包
```

### 虚拟环境

```bash
holysecure venv                     # 查看虚拟环境状态
holysecure venv install <package>   # 安装到虚拟环境
holysecure venv list                # 列出已安装工具
holysecure venv clean               # 清理虚拟环境
```

## 🔧 高级用法

### 批量安装

```bash
# 安装安全工具集
holysecure install security

# 安装开发工具集
holysecure install dev

# 安装数据库工具集
holysecure install database
```

### 持久化工具

```bash
# 安装到虚拟环境（持久化）
holysecure venv install docker.io
holysecure venv install python3

# 之后运行更快
holysecure run docker --version
```

## � 包统计

- **总包数**: 93,946
- **安全工具**: 809
- **Python 包**: 6,624
- **开发工具**: 9,800
- **数据库**: 2,500
- **网络工具**: 3,289
- **容器工具**: 592

## 🏗️ 架构

```
holysecure
    ↓
检查工具是否可用
    ↓
否 → apt-get download → 解压到虚拟环境 → 运行
是 → 直接运行
```

## 💻 系统要求

- Ubuntu 20.04 LTS / 22.04 LTS / 24.04 LTS
- 磁盘空间: 根据使用情况（按需下载）
- 网络: 互联网连接（首次下载包时）

## 🔒 安全特性

- **隔离运行**: 所有工具在虚拟环境中运行
- **不影响系统**: 不修改系统包
- **自动清理**: 可选的自动清理临时文件
- **权限控制**: 最小权限原则

## � 示例

### 示例 1: 快速扫描

```bash
# 无需安装 nmap，直接使用
holysecure run nmap -sV localhost
```

### 示例 2: 运行 Python 脚本

```bash
# 无需安装 Python 包，直接运行
holysecure run python3 -c "print('Hello HolySecure')"
```

### 示例 3: 容器管理

```bash
# 无需安装 Docker，直接使用
holysecure run docker ps
holysecure run docker images
```

### 示例 4: 搜索和使用

```bash
# 搜索工具
holysecure search vulnerability

# 运行找到的工具
holysecure run openvas-scanner
```

## 🤝 对比

### 传统方式

```bash
sudo apt install nmap          # 需要 root
sudo apt install docker.io     # 修改系统
sudo apt install python3-pip   # 可能冲突
```

### HolySecure 方式

```bash
holysecure run nmap            # 无需 root
holysecure run docker          # 不修改系统
holysecure run python3         # 无冲突
```

## 🎉 开始使用

```bash
# 1. 安装
sudo apt install holysecure

# 2. 运行任何工具
holysecure run <tool-name>

# 3. 就这么简单！
```

## 📄 许可证

MIT License

## 🔗 相关链接

- GitHub: https://github.com/holysecure/holysecure
- 文档: https://docs.holysecure.org
- Issues: https://github.com/holysecure/holysecure/issues

---

**HolySecure** - 让 Ubuntu 包管理变得简单 🚀
