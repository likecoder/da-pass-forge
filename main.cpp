#include "password_generator.h"
#include <iostream>
#include <string>
#include <cstdlib>

// 显示帮助信息
void showHelp() {
    std::cout << "密码生成器使用说明:\n" << std::endl;
    std::cout << "选项:\n" << std::endl;
    std::cout << "  -h, --help                显示此帮助信息\n" << std::endl;
    std::cout << "  -l, --length <长度>        设置密码长度 (默认: 12)\n" << std::endl;
    std::cout << "  -n, --count <数量>         设置生成密码的数量 (默认: 1)\n" << std::endl;
    std::cout << "  -u, --uppercase           包含大写字母 (默认: 启用)\n" << std::endl;
    std::cout << "  -U, --no-uppercase        不包含大写字母\n" << std::endl;
    std::cout << "  -l, --lowercase           包含小写字母 (默认: 启用)\n" << std::endl;
    std::cout << "  -L, --no-lowercase        不包含小写字母\n" << std::endl;
    std::cout << "  -d, --digits              包含数字 (默认: 启用)\n" << std::endl;
    std::cout << "  -D, --no-digits           不包含数字\n" << std::endl;
    std::cout << "  -s, --special             包含特殊字符 (默认: 启用)\n" << std::endl;
    std::cout << "  -S, --no-special          不包含特殊字符\n" << std::endl;
    std::cout << "  -x, --exclude-similar     排除易混淆字符 (默认: 启用)\n" << std::endl;
    std::cout << "  -X, --include-similar     包含易混淆字符\n" << std::endl;
    std::cout << "  -w, --word-mode           使用单词组合模式\n" << std::endl;
    std::cout << "  -W, --word-count <数量>    设置单词组合模式中的单词数量 (默认: 4)\n" << std::endl;
    std::cout << "  -S, --separator <分隔符>   设置单词分隔符 (默认: '-')\n" << std::endl;
    std::cout << "  -f, --dictionary <路径>    指定外部词典文件路径\n" << std::endl;
    std::cout << "\n示例:\n" << std::endl;
    std::cout << "  生成1个16位的标准密码:\n" << std::endl;
    std::cout << "    pass-forge -l 16\n" << std::endl;
    std::cout << "  生成5个仅包含大小写字母和数字的12位密码:\n" << std::endl;
    std::cout << "    pass-forge -n 5 -S\n" << std::endl;
    std::cout << "  生成1个由3个单词组成的短语密码:\n" << std::endl;
    std::cout << "    pass-forge -w -W 3\n" << std::endl;
    std::cout << "  生成使用自定义分隔符的单词密码:\n" << std::endl;
    std::cout << "    pass-forge -w --separator _\n" << std::endl;
}

// 解析命令行参数
void parseArguments(int argc, char* argv[], PasswordOptions& options, int& count) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            showHelp();
            exit(0);
        } else if (arg == "-l" || arg == "--length") {
            if (i + 1 < argc) {
                options.length = std::stoi(argv[++i]);
            }
        } else if (arg == "-n" || arg == "--count") {
            if (i + 1 < argc) {
                count = std::stoi(argv[++i]);
            }
        } else if (arg == "-U" || arg == "--no-uppercase") {
            options.include_uppercase = false;
        } else if (arg == "-u" || arg == "--uppercase") {
            options.include_uppercase = true;
        } else if (arg == "-L" || arg == "--no-lowercase") {
            options.include_lowercase = false;
        } else if (arg == "-l" || arg == "--lowercase") {
            options.include_lowercase = true;
        } else if (arg == "-D" || arg == "--no-digits") {
            options.include_digits = false;
        } else if (arg == "-d" || arg == "--digits") {
            options.include_digits = true;
        } else if (arg == "-S" || arg == "--no-special") {
            options.include_special = false;
        } else if (arg == "-s" || arg == "--special") {
            options.include_special = true;
        } else if (arg == "-X" || arg == "--include-similar") {
            options.exclude_similar = false;
        } else if (arg == "-x" || arg == "--exclude-similar") {
            options.exclude_similar = true;
        } else if (arg == "-w" || arg == "--word-mode") {
            options.use_word_mode = true;
        } else if (arg == "-W" || arg == "--word-count") {
            if (i + 1 < argc) {
                options.word_count = std::stoi(argv[++i]);
            }
        } else if (arg == "--separator") {
            if (i + 1 < argc) {
                options.word_separator = argv[++i];
            }
        } else if (arg == "-f" || arg == "--dictionary") {
            if (i + 1 < argc) {
                PasswordGenerator generator;
                generator.loadDictionary(argv[++i]);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    PasswordOptions options;
    int count = 1;
    
    // 解析命令行参数
    parseArguments(argc, argv, options, count);
    
    try {
        PasswordGenerator generator;
        
        // 验证选项
        if (options.length <= 0) {
            std::cerr << "错误: 密码长度必须大于0" << std::endl;
            return 1;
        }
        
        if (count <= 0) {
            std::cerr << "错误: 生成数量必须大于0" << std::endl;
            return 1;
        }
        
        // 确保至少选择了一种字符类型（非单词模式下）
        if (!options.use_word_mode && 
            !options.include_uppercase && 
            !options.include_lowercase && 
            !options.include_digits && 
            !options.include_special) {
            std::cerr << "错误: 请至少选择一种字符类型" << std::endl;
            return 1;
        }
        
        // 生成密码
        std::vector<std::string> passwords = generator.generatePasswords(options, count);
        
        // 输出结果
        std::cout << "\n生成的密码:\n" << std::endl;
        for (size_t i = 0; i < passwords.size(); ++i) {
            const std::string& password = passwords[i];
            PasswordStrength strength = generator.evaluatePasswordStrength(password, options);
            double entropy = generator.calculatePasswordEntropy(password, options);
            
            std::cout << "密码 " << (i + 1) << ": " << password << std::endl;
            std::cout << "  强度: " << generator.getStrengthString(strength) << std::endl;
            std::cout << "  熵值: " << entropy << " bits" << std::endl;
            std::cout << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}