#include "common/config.hpp"
#include "patch/patch_manager.hpp"
#include "cve/cve_tracker.hpp"
#include "monitoring/health_monitor.hpp"
#include <iostream>
#include <csignal>
#include <memory>
#include <thread>
#include <chrono>

using namespace holysecure;

volatile sig_atomic_t running = 1;

void signalHandler(int signum) {
    std::cout << "\n收到信号 " << signum << "，正在关闭服务器..." << std::endl;
    running = 0;
}

int main(int argc, char** argv) {
    std::cout << "HolySecure 服务器启动中..." << std::endl;
    
    // 注册信号处理
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    try {
        // 加载配置
        ServerConfig config;
        
        // 初始化各个模块
        auto patch_mgr = std::make_unique<patch::PatchManager>();
        auto cve_tracker = std::make_unique<cve::CVETracker>();
        auto health_monitor = std::make_unique<monitoring::HealthMonitor>();
        
        std::cout << "服务器监听: " << config.listen_address 
                  << ":" << config.grpc_port << std::endl;
        
        // 启动健康监控
        health_monitor->startMonitoring(60);
        
        // 主循环
        while (running) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        // 清理
        health_monitor->stopMonitoring();
        std::cout << "服务器已安全关闭" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
