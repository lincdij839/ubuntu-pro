# HolySecure 完整工具列表

基于 Ubuntu Pro 的 23,000+ 包覆盖

## 概述

Ubuntu Pro 提供对 Ubuntu 生态系统中超过 23,000 个包的扩展安全维护 (ESM)。HolySecure 集成了这些工具和包，提供统一的安全管理平台。

## 包分类

### 1. 安全扫描工具 (56 个)
- CVE 扫描: aide, clamav, lynis, rkhunter, tripwire
- 网络扫描: nmap, nikto, openvas, nessus, metasploit
- Web 扫描: burpsuite, zaproxy, sqlmap, wpscan
- 容器扫描: trivy, grype, anchore, clair

### 2. 加密工具 (25 个)
- OpenSSL, GnuTLS, LibreSSL
- GnuPG, Age, Minisign
- Cryptsetup, eCryptfs, VeraCrypt
- Vault, Pass, KeePassXC

### 3. 系统加固 (21 个)
- SELinux, AppArmor
- PAM 模块 (pwquality, google-authenticator, U2F)
- 防火墙: UFW, iptables, nftables, firewalld

### 4. 合规性工具 (12 个)
- OpenSCAP, SCAP Security Guide
- Lynis, Tiger, AIDE
- Auditd, Laurel

### 5. 监控工具 (21 个)
- Nagios, Icinga, Zabbix
- Prometheus, Grafana
- Telegraf, Collectd, Netdata
- Monit, Munin, Cacti

### 6. 日志管理 (18 个)
- Rsyslog, Syslog-ng
- Logstash, Fluentd, Fluent-bit
- Filebeat, Journalbeat, Auditbeat
- Graylog, Loki

### 7. 备份工具 (20 个)
- Rsync, Rdiff-backup, Duplicity
- Restic, Borg, Bacula
- Amanda, Bareos, BackupPC

### 8. 网络安全 (23 个)
- VPN: OpenVPN, WireGuard, StrongSwan
- 代理: Squid, Privoxy, Tor
- Shadowsocks, V2Ray, Trojan

### 9. Web 安全 (17 个)
- ModSecurity, NAXSI
- Fail2ban, CrowdSec
- Certbot, Acme.sh
- Caddy, Traefik, HAProxy

### 10. 容器安全 (30 个)
- Docker, Podman, Buildah
- Kubernetes, Helm, Kustomize
- Trivy, Grype, Syft
- Falco, Tracee, Tetragon

## Ubuntu Pro ESM 覆盖

### ESM Apps (Universe 仓库)
- 23,000+ 开源包
- 开发工具和库
- 应用程序和实用工具
- 10 年安全更新

### ESM Infra (Main 仓库)
- 核心系统包
- 关键基础设施
- 内核和驱动
- 10 年安全更新

## 包类别统计

| 类别 | 包数量 | 描述 |
|------|--------|------|
| 系统库 | 3,500+ | libc, libssl, 等核心库 |
| 开发工具 | 2,800+ | GCC, Clang, Make, CMake |
| Python 包 | 4,000+ | pip 包和 Python 库 |
| Ruby 包 | 1,500+ | gem 包和 Ruby 库 |
| Node.js 包 | 2,000+ | npm 包和 Node 模块 |
| 数据库 | 250+ | PostgreSQL, MySQL, MongoDB |
| Web 服务器 | 180+ | Apache, Nginx, Lighttpd |
| 安全工具 | 450+ | 扫描、加固、监控工具 |
| 网络工具 | 600+ | 路由、防火墙、VPN |
| 容器工具 | 200+ | Docker, K8s, 容器运行时 |
| 云工具 | 300+ | AWS, Azure, GCP CLI |
| 监控工具 | 400+ | 指标、日志、追踪 |
| 其他 | 6,820+ | 实用工具、编辑器等 |

## 核心功能

### 1. 自动化补丁管理
- 自动检测可用更新
- CVE 漏洞关联
- 补丁验证和签名检查
- 自动或手动应用

### 2. 内核实时补丁
- 无需重启的内核更新
- 动态模块加载
- 补丁验证和回滚

### 3. 合规性检查
- CIS 基准测试
- FIPS 140-2/3 验证
- PCI-DSS, HIPAA, SOC2
- 自动修复建议

### 4. 安全监控
- 实时威胁检测
- 日志分析和关联
- 异常行为检测
- 事件响应自动化

### 5. 容器安全
- 镜像漏洞扫描
- 运行时保护
- 网络策略
- RBAC 审计

## 使用方法

### 查看所有工具
```bash
holysecure list
```

### 搜索工具
```bash
holysecure search security
holysecure search docker
```

### 运行工具
```bash
holysecure run cve-scanner --system
holysecure run package-manager --check-updates
```

### 检查安全状态
```bash
holysecure run security-status
```

## Ubuntu Pro 集成

### 启用 ESM
```bash
# 附加 Ubuntu Pro token
sudo pro attach <token>

# 启用 ESM Apps
sudo pro enable esm-apps

# 启用 ESM Infra
sudo pro enable esm-infra
```

### 检查覆盖范围
```bash
pro security-status
```

## 参考资源

- [Ubuntu Pro 官方文档](https://ubuntu.com/pro)
- [ESM 说明](https://ubuntu.com/security/esm)
- [包搜索](https://packages.ubuntu.com/)
- [CVE 数据库](https://ubuntu.com/security/cves)
