#pragma once

#include "common/types.hpp"
#include <string>
#include <vector>
#include <memory>

namespace holysecure::tools {

struct PackageInfo {
    std::string name;
    std::string version;
    std::string architecture;
    std::string description;
    std::string repository;
    bool installed;
    bool esm_apps;
    bool esm_infra;
    bool ubuntu_pro_covered;
    std::vector<std::string> cves;
};

struct PackageUpdate {
    std::string package_name;
    std::string current_version;
    std::string available_version;
    std::vector<std::string> fixed_cves;
    bool security_update;
    bool requires_ubuntu_pro;
};

class PackageManager {
public:
    PackageManager();
    ~PackageManager();
    
    // 包查询
    std::vector<PackageInfo> listInstalledPackages();
    PackageInfo getPackageInfo(const std::string& package_name);
    std::vector<PackageInfo> searchPackages(const std::string& query);
    
    // 更新管理
    std::vector<PackageUpdate> checkUpdates();
    std::vector<PackageUpdate> checkSecurityUpdates();
    bool installUpdate(const std::string& package_name);
    bool installSecurityUpdates();
    
    // Ubuntu Pro 集成
    std::vector<PackageInfo> getESMAppsPackages();
    std::vector<PackageInfo> getESMInfraPackages();
    bool enableESMApps();
    bool enableESMInfra();
    
    // 安全状态
    struct SecurityStatus {
        uint32_t total_packages;
        uint32_t main_packages;
        uint32_t universe_packages;
        uint32_t esm_apps_packages;
        uint32_t esm_infra_packages;
        uint32_t updates_available;
        uint32_t security_updates;
        uint32_t cves_fixed;
    };
    
    SecurityStatus getSecurityStatus();
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools
