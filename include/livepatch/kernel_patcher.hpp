#pragma once

#include <string>
#include <memory>
#include <vector>

namespace holysecure::livepatch {

struct LivePatchInfo {
    std::string patch_id;
    std::string kernel_version;
    std::vector<std::string> fixed_cves;
    std::string module_path;
    bool is_loaded;
};

class KernelPatcher {
public:
    KernelPatcher();
    ~KernelPatcher();
    
    // 检查内核是否支持实时补丁
    bool isLivePatchSupported();
    
    // 获取当前内核版本
    std::string getCurrentKernelVersion();
    
    // 获取可用的内核实时补丁
    std::vector<LivePatchInfo> getAvailableLivePatches();
    
    // 加载内核实时补丁模块
    bool loadLivePatch(const std::string& patch_id);
    
    // 卸载内核实时补丁模块
    bool unloadLivePatch(const std::string& patch_id);
    
    // 获取已加载的补丁列表
    std::vector<LivePatchInfo> getLoadedPatches();
    
    // 验证补丁状态
    bool verifyPatchStatus(const std::string& patch_id);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::livepatch
