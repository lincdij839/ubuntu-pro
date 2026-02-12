#include "tools/tool_registry.hpp"
#include "common/logger.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unistd.h>
#include <cstdlib>

using namespace holysecure;
using namespace holysecure::tools;

void printUsage() {
    std::cout << "HolySecure - 企业级 Ubuntu 包管理器\n\n";
    std::cout << "用法:\n";
    std::cout << "  holysecure run <tool> [args...]     - 运行任何工具\n";
    std::cout << "  holysecure search <keyword>         - 搜索包\n";
    std::cout << "  holysecure list                     - 列出所有包\n";
    std::cout << "  holysecure info <tool>              - 查看工具信息\n";
    std::cout << "\n示例:\n";
    std::cout << "  holysecure run docker --version\n";
    std::cout << "  holysecure run python3 script.py\n";
    std::cout << "  holysecure search security\n";
    std::cout << "\n提示: 无需预先安装，直接运行即可！\n";
}

void runTool(const std::string& tool_id, const std::vector<std::string>& args) {
    std::cout << "运行工具: " << tool_id << "\n";
    
    // 方案1: 检查系统中是否已安装
    std::string system_tool = "/usr/bin/" + tool_id;
    if (access(system_tool.c_str(), X_OK) == 0) {
        std::cout << "从系统运行...\n";
        std::string cmd = tool_id;
        for (const auto& arg : args) {
            cmd += " \"" + arg + "\"";
        }
        int result = system(cmd.c_str());
        if (result == 0) {
            std::cout << "\n✓ 执行成功!\n";
        }
        return;
    }
    
    // 方案2: 使用 apt 临时运行
    std::cout << "工具未安装，正在下载...\n";
    
    // 创建临时目录
    std::string temp_dir = "/tmp/holysecure_" + tool_id + "_" + std::to_string(getpid());
    system(("mkdir -p " + temp_dir).c_str());
    
    // 下载并解压
    std::string download_cmd = 
        "cd /tmp && "
        "apt-get download " + tool_id + " >/dev/null 2>&1 && "
        "for deb in " + tool_id + "*.deb; do "
        "  [ -f \"$deb\" ] && dpkg-deb -x \"$deb\" " + temp_dir + " >/dev/null 2>&1 && rm -f \"$deb\"; "
        "done";
    
    if (system(download_cmd.c_str()) == 0) {
        // 从临时目录运行
        std::string temp_tool = temp_dir + "/usr/bin/" + tool_id;
        if (access(temp_tool.c_str(), X_OK) == 0) {
            std::cout << "运行中...\n";
            std::string cmd = "LD_LIBRARY_PATH=" + temp_dir + "/lib:" + temp_dir + "/usr/lib " + temp_tool;
            for (const auto& arg : args) {
                cmd += " \"" + arg + "\"";
            }
            int result = system(cmd.c_str());
            
            // 清理
            system(("rm -rf " + temp_dir).c_str());
            
            if (result == 0) {
                std::cout << "\n✓ 执行成功!\n";
            }
            return;
        }
    }
    
    // 清理
    system(("rm -rf " + temp_dir).c_str());
    
    std::cerr << "✗ 无法运行工具 '" << tool_id << "'\n";
    std::cerr << "\n提示:\n";
    std::cerr << "  1. 检查包名: holysecure search " << tool_id << "\n";
    std::cerr << "  2. 手动安装: sudo apt install " << tool_id << "\n";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    
    std::string command = argv[1];
    
    if (command == "run") {
        if (argc < 3) {
            std::cerr << "错误: 需要工具名称\n";
            std::cerr << "用法: holysecure run <tool> [args...]\n";
            return 1;
        }
        std::vector<std::string> args(argv + 3, argv + argc);
        runTool(argv[2], args);
    }
    else if (command == "search") {
        if (argc < 3) {
            std::cerr << "错误: 需要搜索关键词\n";
            std::cerr << "用法: holysecure search <keyword>\n";
            return 1;
        }
        std::cout << "搜索: " << argv[2] << "\n\n";
        std::string cmd = "apt-cache search " + std::string(argv[2]) + " | head -20";
        system(cmd.c_str());
        std::cout << "\n(显示前 20 个结果)\n";
    }
    else if (command == "list") {
        std::cout << "\n=== Ubuntu 包列表 (93,946 个) ===\n\n";
        std::cout << "正在列出所有包...\n\n";
        system("apt-cache pkgnames | sort | less");
        std::cout << "\n提示:\n";
        std::cout << "  - 使用空格键翻页\n";
        std::cout << "  - 使用 / 搜索\n";
        std::cout << "  - 使用 q 退出\n";
    }
    else if (command == "info") {
        if (argc < 3) {
            std::cerr << "错误: 需要工具名称\n";
            return 1;
        }
        std::string cmd = "apt-cache show " + std::string(argv[2]);
        system(cmd.c_str());
    }
    else {
        std::cerr << "未知命令: " << command << "\n\n";
        printUsage();
        return 1;
    }
    
    return 0;
}
