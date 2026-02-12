#pragma once

#include "tools/tool_registry.hpp"
#include "common/types.hpp"
#include <vector>

namespace holysecure::tools::backup {

enum class BackupType {
    FULL,
    INCREMENTAL,
    DIFFERENTIAL,
    SNAPSHOT
};

enum class BackupStatus {
    PENDING,
    RUNNING,
    COMPLETED,
    FAILED,
    CANCELLED
};

struct BackupJob {
    std::string job_id;
    std::string name;
    BackupType type;
    std::vector<std::string> source_paths;
    std::string destination;
    BackupStatus status;
    Timestamp created_at;
    Timestamp completed_at;
    uint64_t size_bytes;
    bool encrypted;
    bool compressed;
};

class BackupManager : public Tool {
public:
    BackupManager();
    ~BackupManager() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 创建备份
    std::string createBackup(const std::vector<std::string>& paths,
                            const std::string& destination,
                            BackupType type = BackupType::FULL);
    
    // 恢复备份
    bool restoreBackup(const std::string& backup_id,
                      const std::string& restore_path);
    
    // 列出备份
    std::vector<BackupJob> listBackups() const;
    
    // 删除备份
    bool deleteBackup(const std::string& backup_id);
    
    // 验证备份
    bool verifyBackup(const std::string& backup_id);
    
    // 调度备份
    bool scheduleBackup(const std::string& cron_expression,
                       const std::vector<std::string>& paths,
                       const std::string& destination);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

class SnapshotManager : public Tool {
public:
    SnapshotManager();
    ~SnapshotManager() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    std::string createSnapshot(const std::string& volume);
    bool restoreSnapshot(const std::string& snapshot_id);
    std::vector<std::string> listSnapshots() const;
    bool deleteSnapshot(const std::string& snapshot_id);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools::backup
