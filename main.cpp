#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <cstring>
#include <stdexcept>

// 易混淆字符列表
const std::string CONFUSING_CHARS = "0O1lI";

// 内置词典（英文常用单词）
const std::vector<std::string> BUILTIN_DICTIONARY = {
    "apple", "banana", "cherry", "date", "elderberry",
    "fig", "grape", "honeydew", "kiwi", "lemon",
    "mango", "nectarine", "orange", "pear", "pineapple",
    "quince", "raspberry", "strawberry", "tangerine", "watermelon",
    "sun", "moon", "star", "cloud", "rain",
    "wind", "fire", "water", "earth", "stone",
    "happy", "joyful", "brave", "calm", "wise",
    "strong", "swift", "proud", "kind", "gentle"
};

// 密码强度等级
enum class StrengthLevel {
    WEAK,
    MEDIUM,
    STRONG
};

class PasswordGenerator {
private:
    std::random_device rd;
    std::mt19937_64 rng;
    
    // 字符池分类
    std::string uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
    std::string digit_chars = "0123456789";
    std::string symbol_chars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    
    // 过滤易混淆字符
    void filter_confusing_chars(std::string& chars) {
        std::string filtered;
        for (char c : chars) {
            if (CONFUSING_CHARS.find(c) == std::string::npos) {
                filtered += c;
            }
        }
        chars = filtered;
    }
    
    // 从字符串中随机选择一个字符
    char random_char(const std::string& chars) {
        if (chars.empty()) {
            throw std::invalid_argument("Character set is empty");
        }
        std::uniform_int_distribution<> dist(0, chars.size() - 1);
        return chars[dist(rng)];
    }
    
    // 计算信息熵
    double calculate_entropy(size_t length, size_t charset_size) {
        return length * log2(charset_size);
    }
    
public:
    PasswordGenerator() : rng(rd()) {}
    
    // 生成随机密码
    std::string generate_random_password(size_t length, 
                                        bool use_uppercase = true,
                                        bool use_lowercase = true,
                                        bool use_digits = true,
                                        bool use_symbols = true,
                                        bool avoid_confusing = false) {
        
        std::vector<std::string> char_classes;
        std::string full_char_pool;
        
        // 构建字符池
        if (use_uppercase) {
            std::string uc = uppercase_chars;
            if (avoid_confusing) filter_confusing_chars(uc);
            if (!uc.empty()) {
                char_classes.push_back(uc);
                full_char_pool += uc;
            }
        }
        
        if (use_lowercase) {
            std::string lc = lowercase_chars;
            if (avoid_confusing) filter_confusing_chars(lc);
            if (!lc.empty()) {
                char_classes.push_back(lc);
                full_char_pool += lc;
            }
        }
        
        if (use_digits) {
            std::string dg = digit_chars;
            if (avoid_confusing) filter_confusing_chars(dg);
            if (!dg.empty()) {
                char_classes.push_back(dg);
                full_char_pool += dg;
            }
        }
        
        if (use_symbols) {
            char_classes.push_back(symbol_chars);
            full_char_pool += symbol_chars;
        }
        
        if (char_classes.empty()) {
            throw std::invalid_argument("No character classes selected");
        }
        
        if (length < char_classes.size()) {
            throw std::invalid_argument("Password length must be at least the number of character classes");
        }
        
        // 强制包含每一类字符至少一个
        std::string password;
        for (const auto& cls : char_classes) {
            password += random_char(cls);
        }
        
        // 填充剩余字符
        for (size_t i = char_classes.size(); i < length; ++i) {
            password += random_char(full_char_pool);
        }
        
        // 打乱密码
        std::shuffle(password.begin(), password.end(), rng);
        
        return password;
    }
    
    // 生成短语密码
    std::string generate_passphrase(size_t num_words, 
                                   const std::string& separator = "-",
                                   const std::string& dict_path = "") {
        
        std::vector<std::string> dictionary = BUILTIN_DICTIONARY;
        
        // 读取外部词典
        if (!dict_path.empty()) {
            std::ifstream dict_file(dict_path);
            if (dict_file.is_open()) {
                dictionary.clear();
                std::string word;
                while (std::getline(dict_file, word)) {
                    if (!word.empty()) {
                        dictionary.push_back(word);
                    }
                }
                dict_file.close();
            } else {
                std::cerr << "Warning: Could not open dictionary file, using built-in dictionary" << std::endl;
            }
        }
        
        if (dictionary.empty()) {
            throw std::invalid_argument("Dictionary is empty");
        }
        
        std::string passphrase;
        std::uniform_int_distribution<> dist(0, dictionary.size() - 1);
        
        for (size_t i = 0; i < num_words; ++i) {
            if (i > 0) {
                passphrase += separator;
            }
            passphrase += dictionary[dist(rng)];
        }
        
        return passphrase;
    }
    
    // 评估密码强度
    StrengthLevel evaluate_strength(const std::string& password, size_t charset_size = 94) {
        double entropy = calculate_entropy(password.size(), charset_size);
        
        if (entropy < 32) {
            return StrengthLevel::WEAK;
        } else if (entropy < 64) {
            return StrengthLevel::MEDIUM;
        } else {
            return StrengthLevel::STRONG;
        }
    }
    
    // 获取强度等级字符串
    std::string strength_to_string(StrengthLevel level) {
        switch(level) {
            case StrengthLevel::WEAK: return "Weak";
            case StrengthLevel::MEDIUM: return "Medium";
            case StrengthLevel::STRONG: return "Strong";
            default: return "Unknown";
        }
    }
};

void print_usage() {
    std::cout << "Password Generator Usage:" << std::endl;
    std::cout << "  pass-gen [options]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -l <length>    Specify password length (default: 16)" << std::endl;
    std::cout << "  -n <count>     Number of passwords to generate (default: 1)" << std::endl;
    std::cout << "  --no-upper     Exclude uppercase letters" << std::endl;
    std::cout << "  --no-lower     Exclude lowercase letters" << std::endl;
    std::cout << "  --no-digits    Exclude digits" << std::endl;
    std::cout << "  --no-symbols   Exclude special symbols" << std::endl;
    std::cout << "  --avoid-confuse  Avoid visually confusing characters (0,O,1,l,I)" << std::endl;
    std::cout << "  --passphrase <num>  Generate passphrase mode" << std::endl;
    std::cout << "  --sep <separator>  Passphrase word separator (default: -)" << std::endl;
    std::cout << "  --dict <path>   Specify external dictionary file" << std::endl;
    std::cout << "  -h, --help     Show this help message" << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        PasswordGenerator generator;
        
        size_t length = 16;
        size_t count = 1;
        bool use_uppercase = true;
        bool use_lowercase = true;
        bool use_digits = true;
        bool use_symbols = true;
        bool avoid_confusing = false;
        bool passphrase_mode = false;
        size_t passphrase_words = 4;
        std::string separator = "-";
        std::string dict_path = "";
        
        // 解析命令行参数
        for (int i = 1; i < argc; ++i) {
            if (strcmp(argv[i], "-l") == 0 && i + 1 < argc) {
                length = std::stoull(argv[++i]);
            } else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
                count = std::stoull(argv[++i]);
            } else if (strcmp(argv[i], "--no-upper") == 0) {
                use_uppercase = false;
            } else if (strcmp(argv[i], "--no-lower") == 0) {
                use_lowercase = false;
            } else if (strcmp(argv[i], "--no-digits") == 0) {
                use_digits = false;
            } else if (strcmp(argv[i], "--no-symbols") == 0) {
                use_symbols = false;
            } else if (strcmp(argv[i], "--avoid-confuse") == 0) {
                avoid_confusing = true;
            } else if (strcmp(argv[i], "--passphrase") == 0 && i + 1 < argc) {
                passphrase_mode = true;
                passphrase_words = std::stoull(argv[++i]);
            } else if (strcmp(argv[i], "--sep") == 0 && i + 1 < argc) {
                separator = argv[++i];
            } else if (strcmp(argv[i], "--dict") == 0 && i + 1 < argc) {
                dict_path = argv[++i];
            } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
                print_usage();
                return 0;
            } else {
                std::cerr << "Unknown option: " << argv[i] << std::endl;
                print_usage();
                return 1;
            }
        }
        
        // 生成密码
        for (size_t i = 0; i < count; ++i) {
            std::string password;
            StrengthLevel strength;
            
            if (passphrase_mode) {
                password = generator.generate_passphrase(passphrase_words, separator, dict_path);
                // 短语密码强度基于单词数和词典大小
                size_t dict_size = BUILTIN_DICTIONARY.size();
                strength = generator.evaluate_strength(password, dict_size);
            } else {
                password = generator.generate_random_password(length, use_uppercase, use_lowercase, use_digits, use_symbols, avoid_confusing);
                // 计算实际字符集大小
                size_t charset_size = 0;
                if (use_uppercase) charset_size += avoid_confusing ? (26 - 2) : 26;
                if (use_lowercase) charset_size += avoid_confusing ? (26 - 2) : 26;
                if (use_digits) charset_size += avoid_confusing ? (10 - 2) : 10;
                if (use_symbols) charset_size += 32;
                strength = generator.evaluate_strength(password, charset_size);
            }
            
            std::cout << "Password: " << password << " | Strength: " << generator.strength_to_string(strength) << std::endl;
        }
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
