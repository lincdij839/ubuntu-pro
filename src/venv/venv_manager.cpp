#include "venv/venv_manager.hpp"
#include "common/logger.hpp"
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sys/stat.h>

namespace fs = std::filesystem;

namespace holysecure::venv {

VenvManager::VenvManager() {
    // 虚拟环境根目录
    const char* home = getenv("HOME");
    if (home) {
        venv_root_ = std::string(home) + "/.holysecure/venv";
    } else {
        venv_root_ = "/var/lib/holysecure/venv";
    }
    
    // 创建根目录
    fs::create_directories(venv_root_);
}

VenvManager& VenvManager::getInstance() {
    static VenvManager instance;
    return instance;
}

bool VenvManager::createVenv(const std::string& name) {
    std::string venv_path = venv_root_ + "/" + name;
    
    if (fs::exists(venv_path)) {
        Logger::getInstance().warning("虚拟环境已存在: " + name);
        return true;
    }
    
    Logger::getInstance().info("创建虚拟环境: " + name);
    
    // 创建目录结构
    fs::create_directories(venv_path + "/bin");
    fs::create_directories(venv_path + "/lib");
    fs::create_directories(venv_path + "/share");
    fs::create_directories(venv_path + "/etc");
    fs::create_directories(venv_path + "/var/lib/dpkg");
    fs::create_directories(venv_path + "/var/cache/apt");
    
    // 创建 dpkg 状态文件
    std::ofstream status_file(venv_path + "/var/lib/dpkg/status");
    status_file.close();
    
    // 创建激活脚本
    std::ofstream activate(venv_path + "/bin/activate");
    activate << "#!/bin/bash\n";
    activate << "export HOLYSECURE_VENV=\"" << venv_path << "\"\n";
    activate << "export PATH=\"" << venv_path << "/bin:$PATH\"\n";
    activate << "export LD_LIBRARY_PATH=\"" << venv_path << "/lib:$LD_LIBRARY_PATH\"\n";
    activate << "export PKG_CONFIG_PATH=\"" << venv_path << "/lib/pkgconfig:$PKG_CONFIG_PATH\"\n";
    activate << "export DPKG_ROOT=\"" << venv_path << "\"\n";
    activate << "echo \"HolySecure 虚拟环境已激活: " << name << "\"\n";
    activate.close();
    
    chmod((venv_path + "/bin/activate").c_str(), 0755);
    
    Logger::getInstance().info("虚拟环境创建成功: " + venv_path);
    return true;
}

bool VenvManager::activateVenv(const std::string& name) {
    std::string venv_path = venv_root_ + "/" + name;
    
    if (!fs::exists(venv_path)) {
        Logger::getInstance().error("虚拟环境不存在: " + name);
        return false;
    }
    
    current_venv_ = name;
    
    // 设置环境变量
    setenv("HOLYSECURE_VENV", venv_path.c_str(), 1);
    setenv("PATH", (venv_path + "/bin:" + getenv("PATH")).c_str(), 1);
    setenv("LD_LIBRARY_PATH", (venv_path + "/lib:" + 
           (getenv("LD_LIBRARY_PATH") ? getenv("LD_LIBRARY_PATH") : "")).c_str(), 1);
    setenv("DPKG_ROOT", venv_path.c_str(), 1);
    
    Logger::getInstance().info("虚拟环境已激活: " + name);
    return true;
}

bool VenvManager::installPackage(const std::string& package_name) {
    if (current_venv_.empty()) {
        Logger::getInstance().error("未激活虚拟环境");
        return false;
    }
    
    std::string venv_path = venv_root_ + "/" + current_venv_;
    
    Logger::getInstance().info("在虚拟环境中安装包: " + package_name);
    
    // 使用 apt-get 下载包但不安装到系统
    std::string cmd = "apt-get download " + package_name + " 2>&1";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        Logger::getInstance().error("无法下载包");
        return false;
    }
    
    char buffer[256];
    std::string result;
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    pclose(pipe);
    
    // 解压 deb 包到虚拟环境
    std::string deb_file = package_name + "*.deb";
    cmd = "dpkg-deb -x " + deb_file + " " + venv_path + " 2>&1";
    system(cmd.c_str());
    
    // 清理 deb 文件
    system(("rm -f " + deb_file).c_str());
    
    Logger::getInstance().info("包安装成功: " + package_name);
    return true;
}

int VenvManager::runInVenv(const std::string& command, const std::vector<std::string>& args) {
    if (current_venv_.empty()) {
        Logger::getInstance().error("未激活虚拟环境");
        return -1;
    }
    
    std::string venv_path = venv_root_ + "/" + current_venv_;
    
    // 构建完整命令
    std::string full_cmd = venv_path + "/bin/" + command;
    
    // 检查命令是否存在
    if (!fs::exists(full_cmd)) {
        full_cmd = venv_path + "/usr/bin/" + command;
        if (!fs::exists(full_cmd)) {
            Logger::getInstance().error("命令不存在: " + command);
            return -1;
        }
    }
    
    // 添加参数
    for (const auto& arg : args) {
        full_cmd += " " + arg;
    }
    
    // 设置环境并执行
    std::string env_cmd = "LD_LIBRARY_PATH=" + venv_path + "/lib:" + 
                         venv_path + "/usr/lib " + full_cmd;
    
    return system(env_cmd.c_str());
}

std::vector<std::string> VenvManager::listPackages() {
    std::vector<std::string> packages;
    
    if (current_venv_.empty()) {
        return packages;
    }
    
    std::string venv_path = venv_root_ + "/" + current_venv_;
    std::string status_file = venv_path + "/var/lib/dpkg/status";
    
    if (fs::exists(status_file)) {
        std::ifstream file(status_file);
        std::string line;
        while (std::getline(file, line)) {
            if (line.find("Package: ") == 0) {
                packages.push_back(line.substr(9));
            }
        }
    }
    
    return packages;
}

std::string VenvManager::getVenvPath() const {
    if (current_venv_.empty()) {
        return "";
    }
    return venv_root_ + "/" + current_venv_;
}

bool VenvManager::venvExists(const std::string& name) const {
    return fs::exists(venv_root_ + "/" + name);
}

} // namespace holysecure::venv
