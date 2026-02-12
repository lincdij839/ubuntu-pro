cmake_minimum_required(VERSION 3.15)
project(HolySecure VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 查找依赖库
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${OPENSSL_INCLUDE_DIR}
)

# 通用库
add_library(holysecure-common STATIC
    src/common/config.cpp
    src/common/logger.cpp
    src/common/crypto.cpp
)
target_link_libraries(holysecure-common
    OpenSSL::Crypto
)

# 补丁管理
add_library(holysecure-patch STATIC
    src/patch/patch_manager.cpp
)
target_link_libraries(holysecure-patch
    holysecure-common
    OpenSSL::Crypto
)

# CVE 跟踪
add_library(holysecure-cve STATIC
    src/cve/cve_tracker.cpp
)
target_link_libraries(holysecure-cve
    holysecure-common
)

# 监控
add_library(holysecure-monitoring STATIC
    src/monitoring/health_monitor.cpp
)
target_link_libraries(holysecure-monitoring
    holysecure-common
)

# 工具注册
add_library(holysecure-tools STATIC
    src/tools/tool_registry.cpp
    src/tools/package_manager.cpp
)
target_link_libraries(holysecure-tools
    holysecure-common
)

# 服务器
add_executable(holysecure-server
    src/server/main.cpp
)
target_link_libraries(holysecure-server
    holysecure-common
    holysecure-patch
    holysecure-cve
    holysecure-monitoring
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)

# 客户端代理
add_executable(holysecure-agent
    src/agent/main.cpp
)
target_link_libraries(holysecure-agent
    holysecure-common
    holysecure-patch
    holysecure-tools
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)

# CLI 工具
add_executable(holysecure
    src/cli/holysecure_cli.cpp
)
target_link_libraries(holysecure
    holysecure-common
    holysecure-tools
)

# 安装规则
install(TARGETS holysecure-server holysecure-agent holysecure
    RUNTIME DESTINATION bin
)

install(DIRECTORY data/
    DESTINATION share/holysecure/data
    FILES_MATCHING PATTERN "*.json" PATTERN "*.sql"
)

install(DIRECTORY docs/
    DESTINATION share/doc/holysecure
    FILES_MATCHING PATTERN "*.md"
)
