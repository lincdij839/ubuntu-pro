#pragma once

#include <string>
#include <vector>
#include <map>

namespace holysecure::venv {

class VenvManager {
public:
    static VenvManager& getInstance();
    
    // 创建虚拟环境
    bool createVenv(const std::string& name);
    
    // 激活虚拟环境
    bool activateVenv(const std::string& name);
    
    // 在虚拟环境中安装包
    bool installPackage(const std::string& package_name);
    
    // 在虚拟环境中运行命令
    int runInVenv(const std::string& command, const std::vector<std::string>& args);
    
    // 列出虚拟环境中的包
    std::vector<std::string> listPackages();
    
    // 获取虚拟环境路径
    std::string getVenvPath() const;
    
    // 检查虚拟环境是否存在
    bool venvExists(const std::string& name) const;
    
private:
    VenvManager();
    ~VenvManager() = default;
    VenvManager(const VenvManager&) = delete;
    VenvManager& operator=(const VenvManager&) = delete;
    
    std::string current_venv_;
    std::string venv_root_;
    std::map<std::string, std::string> env_vars_;
    
    void setupEnvironment();
    std::string getPackagePath(const std::string& package) const;
};

} // namespace holysecure::venv
