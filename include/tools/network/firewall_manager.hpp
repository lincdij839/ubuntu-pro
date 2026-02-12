#pragma once

#include "tools/tool_registry.hpp"
#include <vector>
#include <string>

namespace holysecure::tools::network {

enum class FirewallAction {
    ACCEPT,
    DROP,
    REJECT,
    LOG
};

enum class Protocol {
    TCP,
    UDP,
    ICMP,
    ALL
};

struct FirewallRule {
    std::string rule_id;
    std::string chain;  // INPUT, OUTPUT, FORWARD
    FirewallAction action;
    Protocol protocol;
    std::string source_ip;
    std::string dest_ip;
    uint16_t source_port;
    uint16_t dest_port;
    std::string comment;
    bool enabled;
};

class FirewallManager : public Tool {
public:
    FirewallManager();
    ~FirewallManager() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 规则管理
    bool addRule(const FirewallRule& rule);
    bool removeRule(const std::string& rule_id);
    bool enableRule(const std::string& rule_id);
    bool disableRule(const std::string& rule_id);
    std::vector<FirewallRule> listRules() const;
    
    // 快速操作
    bool blockIP(const std::string& ip);
    bool unblockIP(const std::string& ip);
    bool allowPort(uint16_t port, Protocol protocol = Protocol::TCP);
    bool blockPort(uint16_t port, Protocol protocol = Protocol::TCP);
    
    // 预设配置
    bool applySecureDefaults();
    bool enableDDoSProtection();
    bool enableRateLimiting(uint32_t rate);
    
    // 状态查询
    std::vector<std::string> getBlockedIPs() const;
    std::map<uint16_t, bool> getPortStatus() const;
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools::network
