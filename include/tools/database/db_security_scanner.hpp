#pragma once

#include "tools/tool_registry.hpp"
#include <vector>
#include <string>

namespace holysecure::tools::database {

enum class DatabaseType {
    POSTGRESQL,
    MYSQL,
    MONGODB,
    REDIS,
    SQLITE
};

struct DatabaseSecurityIssue {
    std::string issue_id;
    std::string title;
    std::string description;
    Severity severity;
    std::string remediation;
    std::string affected_object;
};

struct DatabaseScanResult {
    DatabaseType db_type;
    std::string db_version;
    std::vector<DatabaseSecurityIssue> issues;
    bool weak_passwords_found;
    bool default_credentials_found;
    bool encryption_enabled;
    bool audit_logging_enabled;
    std::vector<std::string> recommendations;
};

class DatabaseSecurityScanner : public Tool {
public:
    DatabaseSecurityScanner();
    ~DatabaseSecurityScanner() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 扫描数据库安全配置
    DatabaseScanResult scanDatabase(DatabaseType type, 
                                   const std::string& connection_string);
    
    // 检查权限配置
    std::vector<DatabaseSecurityIssue> auditPermissions(const std::string& db_name);
    
    // 检查加密配置
    bool checkEncryption(const std::string& db_name);
    
    // 检查审计日志
    bool checkAuditLogging(const std::string& db_name);
    
    // SQL 注入检测
    std::vector<std::string> detectSQLInjectionVulnerabilities();
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools::database
