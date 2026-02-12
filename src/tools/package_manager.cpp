#include "tools/package_manager.hpp"
#include "common/logger.hpp"
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace holysecure::tools {

class PackageManager::Impl {
public:
    std::string executeCommand(const std::string& cmd) {
        std::array<char, 128> buffer;
        std::string result;
        std::unique_ptr<FILE, decltype(&pclose)> pipe(
            popen(cmd.c_str(), "r"), pclose
        );
        
        if (!pipe) {
            return "";
        }
        
        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            result += buffer.data();
        }
        return result;
    }
    
    bool isUbuntuProEnabled() {
        auto output = executeCommand("pro status --format json 2>/dev/null");
        return !output.empty();
    }
};

PackageManager::PackageManager() : impl_(std::make_unique<Impl>()) {}
PackageManager::~PackageManager() = default;

std::vector<PackageInfo> PackageManager::listInstalledPackages() {
    std::vector<PackageInfo> packages;
    
    // 使用 dpkg-query 列出已安装的包
    auto output = impl_->executeCommand(
        "dpkg-query -W -f='${Package}|${Version}|${Architecture}\\n'"
    );
    
    std::istringstream stream(output);
    std::string line;
    
    while (std::getline(stream, line)) {
        PackageInfo pkg;
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        
        if (pos1 != std::string::npos && pos2 != std::string::npos) {
            pkg.name = line.substr(0, pos1);
            pkg.version = line.substr(pos1 + 1, pos2 - pos1 - 1);
            pkg.architecture = line.substr(pos2 + 1);
            pkg.installed = true;
            packages.push_back(pkg);
        }
    }
    
    Logger::getInstance().info(
        "找到 " + std::to_string(packages.size()) + " 个已安装的包"
    );
    
    return packages;
}

PackageInfo PackageManager::getPackageInfo(const std::string& package_name) {
    PackageInfo pkg;
    pkg.name = package_name;
    
    auto output = impl_->executeCommand(
        "apt-cache show " + package_name + " 2>/dev/null"
    );
    
    // 解析输出
    std::istringstream stream(output);
    std::string line;
    
    while (std::getline(stream, line)) {
        if (line.find("Version:") == 0) {
            pkg.version = line.substr(9);
        } else if (line.find("Description:") == 0) {
            pkg.description = line.substr(13);
        }
    }
    
    return pkg;
}

std::vector<PackageUpdate> PackageManager::checkUpdates() {
    std::vector<PackageUpdate> updates;
    
    // 更新包列表
    impl_->executeCommand("apt-get update -qq 2>/dev/null");
    
    // 检查可用更新
    auto output = impl_->executeCommand(
        "apt list --upgradable 2>/dev/null | tail -n +2"
    );
    
    std::istringstream stream(output);
    std::string line;
    
    while (std::getline(stream, line)) {
        PackageUpdate update;
        // 解析更新信息
        size_t pos = line.find('/');
        if (pos != std::string::npos) {
            update.package_name = line.substr(0, pos);
            updates.push_back(update);
        }
    }
    
    return updates;
}

std::vector<PackageUpdate> PackageManager::checkSecurityUpdates() {
    std::vector<PackageUpdate> updates;
    
    // 使用 unattended-upgrades 检查安全更新
    auto output = impl_->executeCommand(
        "unattended-upgrade --dry-run -d 2>&1 | grep 'Packages that will be upgraded'"
    );
    
    return updates;
}

PackageManager::SecurityStatus PackageManager::getSecurityStatus() {
    SecurityStatus status{};
    
    if (impl_->isUbuntuProEnabled()) {
        auto output = impl_->executeCommand("pro security-status --format json");
        // 解析 JSON 输出
        Logger::getInstance().info("Ubuntu Pro 已启用");
    } else {
        Logger::getInstance().warning("Ubuntu Pro 未启用");
    }
    
    auto packages = listInstalledPackages();
    status.total_packages = packages.size();
    
    return status;
}

bool PackageManager::enableESMApps() {
    if (!impl_->isUbuntuProEnabled()) {
        Logger::getInstance().error("需要先启用 Ubuntu Pro");
        return false;
    }
    
    auto output = impl_->executeCommand("pro enable esm-apps");
    return output.find("enabled") != std::string::npos;
}

bool PackageManager::enableESMInfra() {
    if (!impl_->isUbuntuProEnabled()) {
        Logger::getInstance().error("需要先启用 Ubuntu Pro");
        return false;
    }
    
    auto output = impl_->executeCommand("pro enable esm-infra");
    return output.find("enabled") != std::string::npos;
}

} // namespace holysecure::tools
