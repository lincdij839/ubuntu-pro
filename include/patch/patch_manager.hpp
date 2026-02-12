#pragma once

#include "common/types.hpp"
#include <vector>
#include <memory>
#include <functional>

namespace holysecure::patch {

class PatchManager {
public:
    PatchManager();
    ~PatchManager();
    
    // 获取可用补丁列表
    std::vector<PatchInfo> getAvailablePatches(const SystemInfo& system);
    
    // 下载补丁
    bool downloadPatch(const std::string& patch_id, const std::string& dest_path);
    
    // 验证补丁签名
    bool verifyPatchSignature(const std::string& patch_path, const std::string& signature);
    
    // 应用补丁
    bool applyPatch(const std::string& patch_id, 
                    std::function<void(int)> progress_callback = nullptr);
    
    // 回滚补丁
    bool rollbackPatch(const std::string& patch_id);
    
    // 获取补丁状态
    PatchStatus getPatchStatus(const std::string& patch_id);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::patch
