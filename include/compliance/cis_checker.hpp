#pragma once

#include <string>
#include <vector>
#include <memory>

namespace holysecure::compliance {

enum class ComplianceLevel {
    LEVEL_1,  // 基础安全
    LEVEL_2   // 高级安全
};

enum class CheckResult {
    PASS,
    FAIL,
    WARNING,
    NOT_APPLICABLE
};

struct CISCheckItem {
    std::string check_id;
    std::string title;
    std::string description;
    ComplianceLevel level;
    CheckResult result;
    std::string details;
    std::string remediation;
};

class CISChecker {
public:
    CISChecker();
    ~CISChecker();
    
    // 运行完整的 CIS 基准检查
    std::vector<CISCheckItem> runFullAudit(ComplianceLevel level = ComplianceLevel::LEVEL_1);
    
    // 运行特定类别的检查
    std::vector<CISCheckItem> runCategoryAudit(const std::string& category);
    
    // 运行单个检查项
    CISCheckItem runSingleCheck(const std::string& check_id);
    
    // 自动修复失败项（如果可能）
    bool autoRemediate(const std::string& check_id);
    
    // 生成合规报告
    std::string generateReport(const std::vector<CISCheckItem>& results);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::compliance
