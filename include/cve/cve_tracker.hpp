#pragma once

#include "common/types.hpp"
#include <vector>
#include <memory>

namespace holysecure::cve {

class CVETracker {
public:
    CVETracker();
    ~CVETracker();
    
    // 从 NVD 数据库同步 CVE 信息
    bool syncCVEDatabase();
    
    // 检查系统漏洞
    std::vector<CVEInfo> scanSystemVulnerabilities(const SystemInfo& system);
    
    // 根据 CVE ID 获取详细信息
    CVEInfo getCVEDetails(const std::string& cve_id);
    
    // 获取影响特定包的 CVE 列表
    std::vector<CVEInfo> getCVEsByPackage(const std::string& package_name);
    
    // 获取高危 CVE 列表
    std::vector<CVEInfo> getCriticalCVEs(Severity min_severity = Severity::HIGH);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::cve
