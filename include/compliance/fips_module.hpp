#pragma once

#include <string>
#include <memory>
#include <vector>

namespace holysecure::compliance {

class FIPSModule {
public:
    FIPSModule();
    ~FIPSModule();
    
    // 检查 FIPS 模式是否启用
    bool isFIPSEnabled();
    
    // 启用 FIPS 模式
    bool enableFIPSMode();
    
    // 禁用 FIPS 模式
    bool disableFIPSMode();
    
    // 验证加密库是否符合 FIPS 140-2
    bool verifyCryptoCompliance();
    
    // 获取 FIPS 批准的算法列表
    std::vector<std::string> getApprovedAlgorithms();
    
    // 测试加密功能
    bool runSelfTest();
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::compliance
