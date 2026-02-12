add_library(holysecure-tools STATIC
    tool_registry.cpp
    security/vulnerability_scanner.cpp
    security/kernel_scanner.cpp
    security/network_scanner.cpp
    network/firewall_manager.cpp
    network/vpn_manager.cpp
    network/ssl_manager.cpp
    backup/backup_manager.cpp
    backup/snapshot_manager.cpp
    container/container_scanner.cpp
    container/k8s_security.cpp
    database/db_security_scanner.cpp
    encryption/key_manager.cpp
    encryption/disk_encryption.cpp
    performance/system_optimizer.cpp
    audit/security_auditor.cpp
)

target_link_libraries(holysecure-tools
    holysecure-common
    OpenSSL::Crypto
)
