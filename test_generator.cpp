#include <iostream>
#include "pass_generator.cpp" // 包含密码生成器实现

int main() {
    try {
        PasswordGenerator generator;

        std::cout << "=== 密码生成器测试 ===\n\n";

        // 测试1: 生成单个随机密码
        std::cout << "1. 生成单个随机密码 (12位，包含所有字符类型):\n";
        std::string password1 = generator.generatePassword();
        std::cout << "   密码: " << password1 << std::endl;
        std::cout << "   强度: " << generator.evaluateStrength(password1) << std::endl;
        std::cout << "   熵值: " << generator.calculateEntropy(password1) << " bits\n\n";

        // 测试2: 生成多个随机密码
        std::cout << "2. 生成5个随机密码 (10位，不包含特殊符号):\n";
        generator.setLength(10);
        generator.setCharOptions(true, true, true, false);
        std::vector<std::string> passwords = generator.generateBatch(5);
        for (int i = 0; i < passwords.size(); ++i) {
            std::cout << "   " << i + 1 << ". " << passwords[i] 
                      << " (强度: " << generator.evaluateStrength(passwords[i]) << ")" << std::endl;
        }
        std::cout << std::endl;

        // 测试3: 生成过滤易混淆字符的密码
        std::cout << "3. 生成过滤易混淆字符的密码 (16位):\n";
        generator.setLength(16);
        generator.setCharOptions(true, true, true, true);
        generator.setFilterConfusing(true);
        std::string password3 = generator.generatePassword();
        std::cout << "   密码: " << password3 << std::endl;
        std::cout << "   强度: " << generator.evaluateStrength(password3) << std::endl;
        std::cout << "   熵值: " << generator.calculateEntropy(password3) << " bits\n\n";

        std::cout << "=== 测试完成 ===\n";

    } catch (const std::exception& e) {
        std::cerr << "测试过程中发生错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
