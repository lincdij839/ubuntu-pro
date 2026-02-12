#pragma once

#include <string>
#include <cstdint>

namespace holysecure {

struct ServerConfig {
    std::string listen_address = "0.0.0.0";
    uint16_t grpc_port = 50051;
    uint16_t http_port = 8080;
    
    std::string db_host = "localhost";
    uint16_t db_port = 5432;
    std::string db_name = "holysecure";
    std::string db_user = "holysecure";
    std::string db_password;
    
    std::string redis_host = "localhost";
    uint16_t redis_port = 6379;
    
    std::string tls_cert_path = "/etc/holysecure/certs/server.crt";
    std::string tls_key_path = "/etc/holysecure/certs/server.key";
    std::string ca_cert_path = "/etc/holysecure/certs/ca.crt";
};

struct AgentConfig {
    std::string server_address = "localhost:50051";
    uint32_t heartbeat_interval = 60; // seconds
    
    std::string client_cert_path = "/etc/holysecure/certs/client.crt";
    std::string client_key_path = "/etc/holysecure/certs/client.key";
    std::string ca_cert_path = "/etc/holysecure/certs/ca.crt";
    
    bool auto_apply_patches = false;
    bool enable_livepatch = true;
};

} // namespace holysecure
