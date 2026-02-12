#pragma once

#include <string>
#include <memory>
#include <map>
#include <functional>

namespace holysecure::monitoring {

struct SystemMetrics {
    float cpu_usage;
    float memory_usage;
    float disk_usage;
    uint64_t network_rx_bytes;
    uint64_t network_tx_bytes;
    uint32_t process_count;
    float load_average[3];
};

struct ServiceStatus {
    std::string service_name;
    bool is_running;
    uint32_t pid;
    uint64_t uptime_seconds;
    float cpu_percent;
    uint64_t memory_bytes;
};

class HealthMonitor {
public:
    HealthMonitor();
    ~HealthMonitor();
    
    // 获取系统指标
    SystemMetrics getSystemMetrics();
    
    // 获取服务状态
    std::vector<ServiceStatus> getServiceStatuses();
    
    // 检查特定服务
    ServiceStatus checkService(const std::string& service_name);
    
    // 设置告警阈值
    void setAlertThreshold(const std::string& metric, float threshold);
    
    // 注册告警回调
    void registerAlertCallback(std::function<void(const std::string&, float)> callback);
    
    // 开始监控
    void startMonitoring(uint32_t interval_seconds = 60);
    
    // 停止监控
    void stopMonitoring();
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::monitoring
