#pragma once

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <map>

namespace holysecure::tools {

enum class ToolCategory {
    SECURITY_SCAN,
    PATCH_MANAGEMENT,
    COMPLIANCE,
    INTRUSION_DETECTION,
    SYSTEM_MONITORING,
    LOG_MANAGEMENT,
    BACKUP_RECOVERY,
    NETWORK_SECURITY,
    NETWORK_DIAGNOSTICS,
    CONTAINER_SECURITY,
    DATABASE_TOOLS,
    ENCRYPTION,
    AUTHENTICATION,
    AUDIT,
    PERFORMANCE,
    DEVELOPMENT
};

enum class ToolStatus {
    AVAILABLE,
    RUNNING,
    STOPPED,
    ERROR,
    DISABLED
};

struct ToolInfo {
    std::string tool_id;
    std::string name;
    std::string description;
    std::string version;
    ToolCategory category;
    ToolStatus status;
    std::vector<std::string> dependencies;
    bool requires_root;
    std::string executable_path;
};

struct ToolResult {
    bool success;
    int exit_code;
    std::string output;
    std::string error;
    std::map<std::string, std::string> metadata;
};

class Tool {
public:
    virtual ~Tool() = default;
    
    virtual ToolInfo getInfo() const = 0;
    virtual ToolResult execute(const std::vector<std::string>& args) = 0;
    virtual bool isAvailable() const = 0;
    virtual void configure(const std::map<std::string, std::string>& config) = 0;
};

class ToolRegistry {
public:
    static ToolRegistry& getInstance();
    
    // 注册工具
    void registerTool(std::unique_ptr<Tool> tool);
    
    // 获取所有工具
    std::vector<ToolInfo> getAllTools() const;
    
    // 按类别获取工具
    std::vector<ToolInfo> getToolsByCategory(ToolCategory category) const;
    
    // 搜索工具
    std::vector<ToolInfo> searchTools(const std::string& query) const;
    
    // 执行工具
    ToolResult executeTool(const std::string& tool_id, 
                          const std::vector<std::string>& args);
    
    // 获取工具信息
    ToolInfo getToolInfo(const std::string& tool_id) const;
    
    // 检查工具是否可用
    bool isToolAvailable(const std::string& tool_id) const;
    
private:
    ToolRegistry();
    ~ToolRegistry();
    ToolRegistry(const ToolRegistry&) = delete;
    ToolRegistry& operator=(const ToolRegistry&) = delete;
    
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools
