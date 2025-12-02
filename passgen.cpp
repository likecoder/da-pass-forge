#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <getopt.h>
#include <stdexcept>

// 字符集定义
const std::string UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const std::string NUMBERS = "0123456789";
const std::string SYMBOLS = "!@#$%^&*()_+-=[]{}|;:,.<>?";
const std::string AMBIGUOUS = "0O1lI";

// 内置词典（简化版）
const std::vector<std::string> DEFAULT_DICTIONARY = {
    "apple", "banana", "cherry", "date", "elderberry", "fig", "grape",
    "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear",
    "quince", "raspberry", "strawberry", "tangerine", "ugli", "vanilla",
    "watermelon", "xylophone", "yogurt", "zebra"
};

// 密码生成器类
class PasswordGenerator {
private:
    // 密码学安全随机数生成器
    std::random_device rd;
    std::mt19937 rng;
    
    // 配置选项
    int length;
    bool use_uppercase;
    bool use_lowercase;
    bool use_numbers;
    bool use_symbols;
    bool exclude_ambiguous;
    bool phrase_mode;
    int phrase_words;
    std::string phrase_separator;
    
    // 构建字符池
    std::string build_char_pool() {
        std::string pool;
        
        if (use_uppercase) {
            pool += UPPERCASE;
        }
        if (use_lowercase) {
            pool += LOWERCASE;
        }
        if (use_numbers) {
            pool += NUMBERS;
        }
        if (use_symbols) {
            pool += SYMBOLS;
        }
        
        // 排除易混淆字符
        if (exclude_ambiguous) {
            std::string filtered_pool;
            for (char c : pool) {
                if (AMBIGUOUS.find(c) == std::string::npos) {
                    filtered_pool += c;
                }
            }
            pool = filtered_pool;
        }
        
        if (pool.empty()) {
            throw std::invalid_argument("No character sets selected");
        }
        
        return pool;
    }
    
    // 强制包含各类字符
    std::string generate_with_forced_inclusion(const std::string& pool) {
        std::string password;
        std::vector<std::string> required_chars;
        
        // 收集各类字符
        if (use_uppercase) {
            required_chars.push_back(UPPERCASE);
        }
        if (use_lowercase) {
            required_chars.push_back(LOWERCASE);
        }
        if (use_numbers) {
            required_chars.push_back(NUMBERS);
        }
        if (use_symbols) {
            required_chars.push_back(SYMBOLS);
        }
        
        // 确保每类至少一个字符
        for (const auto& char_set : required_chars) {
            std::uniform_int_distribution<int> dist(0, char_set.size() - 1);
            char c = char_set[dist(rng)];
            
            // 确保字符在过滤后的字符池中
            if (pool.find(c) != std::string::npos) {
                password += c;
            }
        }
        
        // 填充剩余字符
        std::uniform_int_distribution<int> dist(0, pool.size() - 1);
        while (password.size() < length) {
            password += pool[dist(rng)];
        }
        
        // 随机打乱
        std::shuffle(password.begin(), password.end(), rng);
        
        return password;
    }
    
    // 从词典生成短语密码
    std::string generate_phrase_password() {
        std::vector<std::string> dictionary = DEFAULT_DICTIONARY;
        
        // 检查词典大小
        if (dictionary.size() < phrase_words) {
            throw std::invalid_argument("Dictionary too small for requested phrase length");
        }
        
        std::string phrase;
        std::vector<int> used_indices;
        
        // 随机选择不重复的单词
        std::uniform_int_distribution<int> dist(0, dictionary.size() - 1);
        for (int i = 0; i < phrase_words; ++i) {
            int index;
            do {
                index = dist(rng);
            } while (std::find(used_indices.begin(), used_indices.end(), index) != used_indices.end());
            
            used_indices.push_back(index);
            phrase += dictionary[index];
            
            if (i < phrase_words - 1) {
                phrase += phrase_separator;
            }
        }
        
        return phrase;
    }
    
public:
    // 构造函数
    PasswordGenerator() : rng(rd()) {
        length = 12;
        use_uppercase = true;
        use_lowercase = true;
        use_numbers = true;
        use_symbols = true;
        exclude_ambiguous = false;
        phrase_mode = false;
        phrase_words = 4;
        phrase_separator = "-";
    }
    
    // 设置选项
    void set_length(int len) {
        if (len < 1) {
            throw std::invalid_argument("Password length must be at least 1");
        }
        length = len;
    }
    
    void set_uppercase(bool enabled) {
        use_uppercase = enabled;
    }
    
    void set_lowercase(bool enabled) {
        use_lowercase = enabled;
    }
    
    void set_numbers(bool enabled) {
        use_numbers = enabled;
    }
    
    void set_symbols(bool enabled) {
        use_symbols = enabled;
    }
    
    void set_exclude_ambiguous(bool enabled) {
        exclude_ambiguous = enabled;
    }
    
    void set_phrase_mode(bool enabled) {
        phrase_mode = enabled;
    }
    
    void set_phrase_words(int count) {
        if (count < 1) {
            throw std::invalid_argument("Phrase word count must be at least 1");
        }
        phrase_words = count;
    }
    
    void set_phrase_separator(const std::string& sep) {
        phrase_separator = sep;
    }
    
    // 生成单个密码
    std::string generate() {
        if (phrase_mode) {
            return generate_phrase_password();
        }
        
        std::string pool = build_char_pool();
        return generate_with_forced_inclusion(pool);
    }
    
    // 批量生成密码
    std::vector<std::string> generate_batch(int count) {
        std::vector<std::string> passwords;
        for (int i = 0; i < count; ++i) {
            passwords.push_back(generate());
        }
        return passwords;
    }
    
    // 计算信息熵
    double calculate_entropy(const std::string& password) {
        std::string pool = build_char_pool();
        int pool_size = pool.size();
        
        if (pool_size <= 1) {
            return 0.0;
        }
        
        return password.length() * log2(pool_size);
    }
    
    // 密码强度评级
    std::string get_strength_rating(const std::string& password) {
        double entropy = calculate_entropy(password);
        
        if (entropy < 64) {
            return "Weak";
        } else if (entropy < 80) {
            return "Medium";
        } else {
            return "Strong";
        }
    }
    
    // 获取字符池大小
    int get_pool_size() {
        return build_char_pool().size();
    }
};

// 显示帮助信息
void show_help() {
    std::cout << "Password Generator - High Security Password Generator\n";
    std::cout << "Usage: passgen [OPTIONS]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -l, --length N        Set password length (default: 12)\n";
    std::cout << "  -u, --uppercase       Include uppercase letters (default: yes)\n";
    std::cout << "  -U, --no-uppercase    Exclude uppercase letters\n";
    std::cout << "  -L, --lowercase       Include lowercase letters (default: yes)\n";
    std::cout << "  -n, --no-lowercase    Exclude lowercase letters\n";
    std::cout << "  -d, --digits          Include numbers (default: yes)\n";
    std::cout << "  -D, --no-digits       Exclude numbers\n";
    std::cout << "  -s, --symbols         Include special symbols (default: yes)\n";
    std::cout << "  -S, --no-symbols      Exclude special symbols\n";
    std::cout << "  -a, --no-ambiguous    Exclude ambiguous characters (0, O, 1, l, I)\n";
    std::cout << "  -p, --phrase          Generate phrase password\n";
    std::cout << "  -w, --words N         Number of words in phrase (default: 4)\n";
    std::cout << "  -W, --separator S     Phrase separator (default: '-')\n";
    std::cout << "  -c, --count N         Generate N passwords (default: 1)\n";
    std::cout << "  -h, --help            Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  passgen -l 16 -a\n";
    std::cout << "  passgen -p -w 5 -W '_'\n";
    std::cout << "  passgen -c 10 -l 12\n";
}

// 解析命令行参数
void parse_args(int argc, char* argv[], PasswordGenerator& generator, int& count) {
    static struct option long_options[] = {
        {"length", required_argument, 0, 'l'},
        {"uppercase", no_argument, 0, 'u'},
        {"no-uppercase", no_argument, 0, 'U'},
        {"lowercase", no_argument, 0, 'L'},
        {"no-lowercase", no_argument, 0, 'n'},
        {"digits", no_argument, 0, 'd'},
        {"no-digits", no_argument, 0, 'D'},
        {"symbols", no_argument, 0, 's'},
        {"no-symbols", no_argument, 0, 'S'},
        {"no-ambiguous", no_argument, 0, 'a'},
        {"phrase", no_argument, 0, 'p'},
        {"words", required_argument, 0, 'w'},
        {"separator", required_argument, 0, 'W'},
        {"count", required_argument, 0, 'c'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    
    int option_index = 0;
    int c;
    
    while ((c = getopt_long(argc, argv, "l:uULnDdSa:pw:W:c:h", long_options, &option_index)) != -1) {
        switch (c) {
            case 'l':
                generator.set_length(std::stoi(optarg));
                break;
            case 'u':
                generator.set_uppercase(true);
                break;
            case 'U':
                generator.set_uppercase(false);
                break;
            case 'L':
                generator.set_lowercase(true);
                break;
            case 'n':
                generator.set_lowercase(false);
                break;
            case 'd':
                generator.set_numbers(true);
                break;
            case 'D':
                generator.set_numbers(false);
                break;
            case 's':
                generator.set_symbols(true);
                break;
            case 'S':
                generator.set_symbols(false);
                break;
            case 'a':
                generator.set_exclude_ambiguous(true);
                break;
            case 'p':
                generator.set_phrase_mode(true);
                break;
            case 'w':
                generator.set_phrase_words(std::stoi(optarg));
                break;
            case 'W':
                generator.set_phrase_separator(optarg);
                break;
            case 'c':
                count = std::stoi(optarg);
                break;
            case 'h':
                show_help();
                exit(0);
            default:
                show_help();
                exit(1);
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        PasswordGenerator generator;
        int count = 1;
        
        // 解析命令行参数
        parse_args(argc, argv, generator, count);
        
        // 生成密码
        std::vector<std::string> passwords = generator.generate_batch(count);
        
        // 输出结果
        for (const auto& password : passwords) {
            double entropy = generator.calculate_entropy(password);
            std::string strength = generator.get_strength_rating(password);
            
            std::cout << "Password: " << password << std::endl;
            std::cout << "Length: " << password.length() << std::endl;
            std::cout << "Entropy: " << entropy << " bits" << std::endl;
            std::cout << "Strength: " << strength << std::endl;
            std::cout << "------------------------" << std::endl;
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}