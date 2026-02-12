#pragma once

#include "common/types.hpp"
#include <string>
#include <memory>
#include <vector>

namespace holysecure::ids {

enum class ThreatLevel {
    CRITICAL,
    HIGH,
    MEDIUM,
    LOW
};

struct SecurityEvent {
    std::string event_id;
    ThreatLevel level;
    std::string event_type;
    std::string source_ip;
    std::string description;
    Timestamp timestamp;
    std::map<std::string, std::string> metadata;
};

class IntrusionDetector {
public:
    IntrusionDetector();
    ~IntrusionDetector();
    
    // 启动入侵检测
    bool start();
    
    // 停止入侵检测
    void stop();
    
    // 分析日志文件
    std::vector<SecurityEvent> analyzeLogFile(const std::string& log_path);
    
    // 实时监控网络流量
    void monitorNetworkTraffic();
    
    // 检测异常登录
    std::vector<SecurityEvent> detectAnomalousLogins();
    
    // 检测文件完整性变化
    std::vector<SecurityEvent> checkFileIntegrity(const std::vector<std::string>& paths);
    
    // 获取最近的安全事件
    std::vector<SecurityEvent> getRecentEvents(uint32_t limit = 100);
    
    // 添加自定义规则
    bool addDetectionRule(const std::string& rule_name, const std::string& pattern);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::ids
