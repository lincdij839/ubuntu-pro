#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <memory>

namespace holysecure {

using Timestamp = std::chrono::system_clock::time_point;

enum class Severity {
    CRITICAL,
    HIGH,
    MEDIUM,
    LOW,
    INFO
};

enum class PatchStatus {
    PENDING,
    DOWNLOADING,
    APPLYING,
    APPLIED,
    FAILED,
    ROLLBACK
};

struct CVEInfo {
    std::string cve_id;
    std::string description;
    Severity severity;
    float cvss_score;
    std::vector<std::string> affected_packages;
    Timestamp published_date;
    std::string patch_url;
};

struct PatchInfo {
    std::string patch_id;
    std::string package_name;
    std::string version;
    std::vector<std::string> cve_list;
    PatchStatus status;
    Timestamp created_at;
    std::string signature;
};

struct SystemInfo {
    std::string hostname;
    std::string os_version;
    std::string kernel_version;
    std::string architecture;
    std::vector<std::string> installed_packages;
};

} // namespace holysecure
