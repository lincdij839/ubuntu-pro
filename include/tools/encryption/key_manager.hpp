#pragma once

#include "tools/tool_registry.hpp"
#include <vector>
#include <string>

namespace holysecure::tools::encryption {

enum class KeyType {
    RSA_2048,
    RSA_4096,
    ECDSA_P256,
    ECDSA_P384,
    AES_256,
    ED25519
};

enum class KeyUsage {
    SIGNING,
    ENCRYPTION,
    AUTHENTICATION,
    KEY_AGREEMENT
};

struct KeyInfo {
    std::string key_id;
    std::string name;
    KeyType type;
    KeyUsage usage;
    Timestamp created_at;
    Timestamp expires_at;
    bool is_active;
    std::string fingerprint;
};

class KeyManager : public Tool {
public:
    KeyManager();
    ~KeyManager() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    // 密钥生成
    std::string generateKey(KeyType type, KeyUsage usage, const std::string& name);
    
    // 密钥导入导出
    bool importKey(const std::string& key_data, const std::string& name);
    std::string exportKey(const std::string& key_id, bool include_private = false);
    
    // 密钥管理
    std::vector<KeyInfo> listKeys() const;
    bool deleteKey(const std::string& key_id);
    bool rotateKey(const std::string& key_id);
    
    // 加密解密
    std::string encrypt(const std::string& key_id, const std::string& plaintext);
    std::string decrypt(const std::string& key_id, const std::string& ciphertext);
    
    // 签名验证
    std::string sign(const std::string& key_id, const std::string& data);
    bool verify(const std::string& key_id, const std::string& data, 
               const std::string& signature);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

class DiskEncryptionTool : public Tool {
public:
    DiskEncryptionTool();
    ~DiskEncryptionTool() override;
    
    ToolInfo getInfo() const override;
    ToolResult execute(const std::vector<std::string>& args) override;
    bool isAvailable() const override;
    void configure(const std::map<std::string, std::string>& config) override;
    
    bool encryptDisk(const std::string& device, const std::string& passphrase);
    bool decryptDisk(const std::string& device);
    bool isEncrypted(const std::string& device);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace holysecure::tools::encryption
