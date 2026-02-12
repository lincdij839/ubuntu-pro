#pragma once

#include "tools/tool_registry.hpp"
#include "common/types.hpp"
#include <vector>

namespace holysecure::tools::container {

struct ContainerVulnerability {
    std::string cve_id;
    Severity severity;
    std::string package_name;
    std::string installed_version;
    std::string fixed_version;
    std::string layer_id;
};

struct ImageScanResult {
    std::string image_id;
    std::string image_name;
    std::string image_tag;
    Timestamp scan_time;
    std::vector<ContainerVulnerability> vulnerabilities;
    uint32_t critical_count;
    uint32_t high_count;
    bool passed_policy;
    std::vector<std::string> recommendations;
};

class ContainerScanner : public Tool {
public:
    ContainerScanner();
    ~ContainerScanner() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 扫描 Docker 镜像
    ImageScanResult scanDockerImage(const std::string& image_name);
    
    // 扫描运行中的容器
    ImageScanResult scanRunningContainer(const std::string& container_id);
    
    // 扫描镜像仓库
    std::vector<ImageScanResult> scanRegistry(const std::string& registry_url);
    
    // 检查 Dockerfile 最佳实践
    std::vector<std::string> auditDockerfile(const std::string& dockerfile_path);
    
    // 检查容器运行时配置
    std::vector<std::string> auditContainerRuntime(const std::string& container_id);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

class KubernetesSecurityTool : public Tool {
public:
    KubernetesSecurityTool();
    ~KubernetesSecurityTool() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 扫描 K8s 集群安全配置
    std::vector<std::string> scanClusterSecurity();
    
    // 检查 Pod 安全策略
    std::vector<std::string> auditPodSecurityPolicies();
    
    // 检查 RBAC 配置
    std::vector<std::string> auditRBAC();
    
    // 检查网络策略
    std::vector<std::string> auditNetworkPolicies();
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools::container
