#include "tools/tool_registry.hpp"
#include "common/logger.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdlib>

namespace holysecure::tools {

// 通用工具实现 - 代表 Ubuntu 包
class GenericTool : public Tool {
private:
    std::string name_;
    ToolCategory category_;
    
public:
    GenericTool(const std::string& name, ToolCategory category)
        : name_(name), category_(category) {}
    
    ToolInfo getInfo() const override {
        return ToolInfo{
            .tool_id = name_,
            .name = name_,
            .description = "Ubuntu 包: " + name_,
            .version = "latest",
            .category = category_,
            .status = isAvailable() ? ToolStatus::AVAILABLE : ToolStatus::DISABLED,
            .dependencies = {},
            .requires_root = false,
            .executable_path = "/usr/bin/" + name_
        };
    }
    
    ToolResult execute(const std::vector<std::string>& args) override {
        // 检查工具是否已安装
        if (!isAvailable()) {
            return ToolResult{
                .success = false,
                .exit_code = -1,
                .output = "",
                .error = "工具未安装: " + name_ + "\n使用以下命令安装: sudo apt install " + name_
            };
        }
        
        // 构建命令
        std::string cmd = name_;
        for (const auto& arg : args) {
            cmd += " " + arg;
        }
        
        // 执行命令并捕获输出
        FILE* pipe = popen((cmd + " 2>&1").c_str(), "r");
        if (!pipe) {
            return ToolResult{
                .success = false,
                .exit_code = -1,
                .output = "",
                .error = "无法执行命令"
            };
        }
        
        std::string output;
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            output += buffer;
        }
        
        int exit_code = pclose(pipe);
        
        return ToolResult{
            .success = (exit_code == 0),
            .exit_code = exit_code,
            .output = output,
            .error = (exit_code != 0) ? "命令执行失败" : ""
        };
    }
    
    bool isAvailable() const override {
        // 检查包是否已安装
        std::string cmd = "dpkg -l " + name_ + " 2>/dev/null | grep -q '^ii'";
        int result = system(cmd.c_str());
        return (result == 0);
    }
    
    void configure(const std::map<std::string, std::string>& config) override {
        // 通用工具不需要配置
    }
};

class ToolRegistry::Impl {
public:
    std::map<std::string, std::unique_ptr<Tool>> tools_;

    // 简单的 JSON 解析器 - 提取工具列表
    std::vector<std::string> parseToolsFromJson(const std::string& json_content, const std::string& category) {
        std::vector<std::string> tools;

        // 查找类别部分
        size_t cat_pos = json_content.find("\"" + category + "\"");
        if (cat_pos == std::string::npos) {
            return tools;
        }

        // 查找 tools 数组
        size_t tools_pos = json_content.find("\"tools\"", cat_pos);
        if (tools_pos == std::string::npos) {
            return tools;
        }

        // 查找数组开始
        size_t array_start = json_content.find("[", tools_pos);
        size_t array_end = json_content.find("]", array_start);

        if (array_start == std::string::npos || array_end == std::string::npos) {
            return tools;
        }

        // 提取工具名称
        std::string array_content = json_content.substr(array_start + 1, array_end - array_start - 1);
        size_t pos = 0;

        while (pos < array_content.length()) {
            size_t quote1 = array_content.find("\"", pos);
            if (quote1 == std::string::npos) break;

            size_t quote2 = array_content.find("\"", quote1 + 1);
            if (quote2 == std::string::npos) break;

            std::string tool_name = array_content.substr(quote1 + 1, quote2 - quote1 - 1);
            if (!tool_name.empty()) {
                tools.push_back(tool_name);
            }

            pos = quote2 + 1;
        }

        return tools;
    }

    void loadToolsFromDatabase() {
        // 尝试多个路径加载工具列表
        std::vector<std::string> paths = {
            "/usr/share/holysecure/data/complete_tools_list.json",
            "/usr/local/share/holysecure/data/complete_tools_list.json",
            "data/complete_tools_list.json",
            "../data/complete_tools_list.json"
        };

        for (const auto& path : paths) {
            std::ifstream file(path);
            if (file.is_open()) {
                Logger::getInstance().info("工具数据库已加载: " + path);

                // 读取整个文件
                std::string content((std::istreambuf_iterator<char>(file)),
                                   std::istreambuf_iterator<char>());

                // 解析并注册工具
                registerToolsFromJson(content);
                return;
            }
        }

        Logger::getInstance().warning("无法加载工具数据库");
    }

    void registerToolsFromJson(const std::string& json_content) {
        // 定义类别映射
        std::vector<std::pair<std::string, ToolCategory>> categories = {
            {"security_scanning", ToolCategory::SECURITY_SCAN},
            {"cryptography", ToolCategory::ENCRYPTION},
            {"system_hardening", ToolCategory::SECURITY_SCAN},
            {"compliance", ToolCategory::COMPLIANCE},
            {"monitoring", ToolCategory::SYSTEM_MONITORING},
            {"log_management", ToolCategory::LOG_MANAGEMENT},
            {"backup", ToolCategory::BACKUP_RECOVERY},
            {"network_security", ToolCategory::NETWORK_SECURITY},
            {"web_security", ToolCategory::NETWORK_SECURITY},
            {"container_security", ToolCategory::CONTAINER_SECURITY},
            {"database_tools", ToolCategory::DATABASE_TOOLS},
            {"programming_languages", ToolCategory::DEVELOPMENT},
            {"development_tools", ToolCategory::DEVELOPMENT},
            {"ci_cd", ToolCategory::DEVELOPMENT},
            {"cloud_tools", ToolCategory::DEVELOPMENT},
            {"performance_tools", ToolCategory::PERFORMANCE},
            {"forensics", ToolCategory::AUDIT},
            {"penetration_testing", ToolCategory::SECURITY_SCAN},
            {"malware_analysis", ToolCategory::SECURITY_SCAN},
            {"incident_response", ToolCategory::INTRUSION_DETECTION}
        };

        int total_registered = 0;

        for (const auto& [cat_name, cat_enum] : categories) {
            auto tool_names = parseToolsFromJson(json_content, cat_name);

            for (const auto& tool_name : tool_names) {
                // 创建通用工具对象
                auto tool = std::make_unique<GenericTool>(tool_name, cat_enum);
                tools_[tool_name] = std::move(tool);
                total_registered++;
            }
        }

        Logger::getInstance().info("已注册 " + std::to_string(total_registered) + " 个工具");
    }
};
;

ToolRegistry::ToolRegistry() : impl_(std::make_unique<Impl>()) {
    impl_->loadToolsFromDatabase();
}

ToolRegistry::~ToolRegistry() = default;

ToolRegistry& ToolRegistry::getInstance() {
    static ToolRegistry instance;
    return instance;
}

void ToolRegistry::registerTool(std::unique_ptr<Tool> tool) {
    auto info = tool->getInfo();
    impl_->tools_[info.tool_id] = std::move(tool);
    Logger::getInstance().info("注册工具: " + info.name);
}

std::vector<ToolInfo> ToolRegistry::getAllTools() const {
    std::vector<ToolInfo> result;
    for (const auto& [id, tool] : impl_->tools_) {
        result.push_back(tool->getInfo());
    }
    return result;
}

std::vector<ToolInfo> ToolRegistry::getToolsByCategory(ToolCategory category) const {
    std::vector<ToolInfo> result;
    for (const auto& [id, tool] : impl_->tools_) {
        auto info = tool->getInfo();
        if (info.category == category) {
            result.push_back(info);
        }
    }
    return result;
}

std::vector<ToolInfo> ToolRegistry::searchTools(const std::string& query) const {
    std::vector<ToolInfo> result;
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), 
                  lower_query.begin(), ::tolower);
    
    for (const auto& [id, tool] : impl_->tools_) {
        auto info = tool->getInfo();
        std::string lower_name = info.name;
        std::transform(lower_name.begin(), lower_name.end(),
                      lower_name.begin(), ::tolower);
        
        if (lower_name.find(lower_query) != std::string::npos ||
            info.description.find(query) != std::string::npos) {
            result.push_back(info);
        }
    }
    return result;
}

ToolResult ToolRegistry::executeTool(const std::string& tool_id,
                                    const std::vector<std::string>& args) {
    auto it = impl_->tools_.find(tool_id);
    if (it == impl_->tools_.end()) {
        return ToolResult{
            .success = false,
            .exit_code = -1,
            .output = "",
            .error = "工具不存在: " + tool_id
        };
    }
    
    return it->second->execute(args);
}

ToolInfo ToolRegistry::getToolInfo(const std::string& tool_id) const {
    auto it = impl_->tools_.find(tool_id);
    if (it != impl_->tools_.end()) {
        return it->second->getInfo();
    }
    return ToolInfo{};
}

bool ToolRegistry::isToolAvailable(const std::string& tool_id) const {
    auto it = impl_->tools_.find(tool_id);
    return it != impl_->tools_.end() && it->second->isAvailable();
}

} // namespace holysecure::tools
