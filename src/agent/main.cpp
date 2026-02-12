#include "common/config.hpp"
#include "common/types.hpp"
#include "patch/patch_manager.hpp"
#include <iostream>
#include <csignal>
#include <unistd.h>
#include <thread>
#include <chrono>

using namespace holysecure;

volatile sig_atomic_t running = 1;

void signalHandler(int signum) {
    std::cout << "\n收到信号 " << signum << "，正在关闭代理..." << std::endl;
    running = 0;
}

SystemInfo collectSystemInfo() {
    SystemInfo info;
    
    char hostname[256];
    gethostname(hostname, sizeof(hostname));
    info.hostname = hostname;
    
    // TODO: 收集更多系统信息
    info.os_version = "Ubuntu 22.04";
    info.kernel_version = "5.15.0";
    info.architecture = "x86_64";
    
    return info;
}

int main(int argc, char** argv) {
    std::cout << "HolySecure 客户端代理启动中..." << std::endl;
    
    // 检查 root 权限
    if (geteuid() != 0) {
        std::cerr << "错误: 需要 root 权限运行" << std::endl;
        return 1;
    }
    
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    try {
        AgentConfig config;
        
        // 初始化模块
        auto patch_mgr = std::make_unique<patch::PatchManager>();
        
        std::cout << "连接到服务器: " << config.server_address << std::endl;
        
        // 收集系统信息
        SystemInfo system_info = collectSystemInfo();
        std::cout << "主机名: " << system_info.hostname << std::endl;
        
        // 主循环 - 心跳和任务处理
        while (running) {
            // 发送心跳
            std::cout << "发送心跳..." << std::endl;
            
            // 检查可用补丁
            auto patches = patch_mgr->getAvailablePatches(system_info);
            if (!patches.empty()) {
                std::cout << "发现 " << patches.size() << " 个可用补丁" << std::endl;
            }
            
            std::this_thread::sleep_for(
                std::chrono::seconds(config.heartbeat_interval)
            );
        }
        
        // 清理
        std::cout << "代理已安全关闭" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
