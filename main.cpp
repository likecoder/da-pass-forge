// pass-forge - 高安全性密码生成器
// Copyright (C) 2025 Your Name
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <random>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <clocale>

using namespace std;

// 字符池配置结构
struct CharConfig {
    bool uppercase = true;
    bool lowercase = true;
    bool digits = true;
    bool symbols = true;
    bool exclude_similar = false;
    vector<char> custom_excludes;
};

// 密码生成配置结构
struct PassConfig {
    int length = 12;
    int count = 1;
    bool phrase_mode = false;
    int phrase_words = 4;
    string phrase_separator = "-";
    string dict_file = "";
    CharConfig char_config;
};

// 密码强度评级
enum Strength { WEAK, MEDIUM, STRONG };

// 全局随机数引擎（Mersenne Twister）
mt19937_64 rng;

// 初始化随机数生成器
void init_random() {
    random_device rd;
    // 使用非确定性随机数设备作为种子
    rng.seed(rd());
}

// 构建字符池
string build_char_pool(const CharConfig& config) {
    string pool;
    
    // 大写字母
    if (config.uppercase) {
        pool += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    }
    
    // 小写字母
    if (config.lowercase) {
        pool += "abcdefghijklmnopqrstuvwxyz";
    }
    
    // 数字
    if (config.digits) {
        pool += "0123456789";
    }
    
    // 特殊符号
    if (config.symbols) {
        pool += "!@#$%^&*()_+-=[]{}|;:,.<>?";
    }
    
    // 移除易混淆字符
    if (config.exclude_similar) {
        const string similar_chars = "0O1lI";
        for (char c : similar_chars) {
            pool.erase(remove(pool.begin(), pool.end(), c), pool.end());
        }
    }
    
    // 移除自定义排除字符
    for (char c : config.custom_excludes) {
        pool.erase(remove(pool.begin(), pool.end(), c), pool.end());
    }
    
    return pool;
}

// 从字符池中随机选择一个字符
char random_char(const string& pool) {
    uniform_int_distribution<> dist(0, pool.size() - 1);
    return pool[dist(rng)];
}

// 生成随机密码
string generate_password(const PassConfig& config) {
    string char_pool = build_char_pool(config.char_config);
    if (char_pool.empty()) {
        throw runtime_error("Error: Character pool is empty!");
    }
    
    string password;
    password.reserve(config.length);
    
    // 确保至少包含每一类字符
    vector<string> required_chars;
    if (config.char_config.uppercase) {
        if (config.char_config.exclude_similar) {
            required_chars.push_back("ABCDEFGHJKLMNPQRSTUVWXYZ"); // 移除O
        } else {
            required_chars.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        }
    }
    if (config.char_config.lowercase) {
        if (config.char_config.exclude_similar) {
            required_chars.push_back("abcdefghijkmnopqrstuvwxyz"); // 移除l
        } else {
            required_chars.push_back("abcdefghijklmnopqrstuvwxyz");
        }
    }
    if (config.char_config.digits) {
        if (config.char_config.exclude_similar) {
            required_chars.push_back("23456789"); // 移除0,1
        } else {
            required_chars.push_back("0123456789");
        }
    }
    if (config.char_config.symbols) {
        required_chars.push_back("!@#$%^&*()_+-=[]{}|;:,.<>?");
    }
    
    // 先添加每一类的至少一个字符
    for (const string& chars : required_chars) {
        password += random_char(chars);
    }
    
    // 填充剩余的字符
    for (int i = password.size(); i < config.length; ++i) {
        password += random_char(char_pool);
    }
    
    // 打乱密码以增加随机性
    shuffle(password.begin(), password.end(), rng);
    
    return password;
}

// 加载内置词典
vector<string> load_builtin_dict() {
    vector<string> dict = {
        "apple", "banana", "cherry", "date", "elderberry",
        "fig", "grape", "honeydew", "kiwi", "lemon",
        "mango", "nectarine", "orange", "peach", "pear",
        "pineapple", "quince", "raspberry", "strawberry", "tangerine",
        "grapefruit", "blueberry", "blackberry", "cranberry", "mulberry",
        "apricot", "plum", "watermelon", "pomegranate", "cantaloupe",
        "avocado", "lime", "passionfruit", "guava", "lychee",
        "persimmon", "jackfruit", "papaya", "starfruit", "dragonfruit"
    };
    return dict;
}

// 加载外部词典
vector<string> load_external_dict(const string& filename) {
    vector<string> dict;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Error: Could not open dictionary file: " + filename);
    }
    
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            dict.push_back(line);
        }
    }
    
    return dict;
}

// 生成短语密码
string generate_phrase(const PassConfig& config) {
    vector<string> dict;
    
    if (!config.dict_file.empty()) {
        dict = load_external_dict(config.dict_file);
    } else {
        dict = load_builtin_dict();
    }
    
    if (dict.empty()) {
        throw runtime_error("Error: Dictionary is empty!");
    }
    
    vector<string> words;
    uniform_int_distribution<> dist(0, dict.size() - 1);
    
    for (int i = 0; i < config.phrase_words; ++i) {
        words.push_back(dict[dist(rng)]);
    }
    
    // 连接单词
    string phrase;
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) {
            phrase += config.phrase_separator;
        }
        phrase += words[i];
    }
    
    return phrase;
}

// 计算密码强度
Strength calculate_strength(const string& password, const string& char_pool) {
    double entropy = log2(pow(char_pool.size(), password.length()));
    
    if (entropy < 32) {
        return WEAK;
    } else if (entropy < 64) {
        return MEDIUM;
    } else {
        return STRONG;
    }
}

// 获取强度描述
string strength_to_string(Strength strength) {
    switch (strength) {
        case WEAK: return "Weak";
        case MEDIUM: return "Medium";
        case STRONG: return "Strong";
        default: return "Unknown";
    }
}

// 显示帮助信息
void show_help() {
    cout << "Usage: pass-forge [OPTIONS]\n";
    cout << "High-security password generator\n\n";
    cout << "Options:\n";
    cout << "  -l, --length <N>        Password length (default: 12)\n";
    cout << "  -c, --count <N>         Number of passwords to generate (default: 1)\n";
    cout << "  -p, --phrase            Use phrase mode (default: false)\n";
    cout << "  -w, --words <N>         Number of words in phrase (default: 4)\n";
    cout << "  -s, --separator <STR>   Phrase separator (default: '-')\n";
    cout << "  -d, --dict <FILE>       Use external dictionary file\n";
    cout << "  --no-uppercase          Exclude uppercase letters\n";
    cout << "  --no-lowercase          Exclude lowercase letters\n";
    cout << "  --no-digits             Exclude digits\n";
    cout << "  --no-symbols            Exclude symbols\n";
    cout << "  --exclude-similar       Exclude visually similar characters (0, O, 1, l, I)\n";
    cout << "  --exclude <CHARS>       Exclude custom characters\n";
    cout << "  -h, --help              Show this help message\n";
    cout << "  -v, --version           Show version\n";
}

// 显示版本信息
void show_version() {
    cout << "pass-forge 1.0.0\n";
    cout << "High-security password generator\n";
    cout << "Copyright (C) 2025 Your Name\n";
}

// 解析命令行参数
PassConfig parse_args(int argc, char* argv[]) {
    PassConfig config;
    
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            show_help();
            exit(0);
        } else if (arg == "-v" || arg == "--version") {
            show_version();
            exit(0);
        } else if (arg == "-l" || arg == "--length") {
            if (++i < argc) {
                config.length = stoi(argv[i]);
                if (config.length < 1) {
                    throw runtime_error("Error: Password length must be at least 1");
                }
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else if (arg == "-c" || arg == "--count") {
            if (++i < argc) {
                config.count = stoi(argv[i]);
                if (config.count < 1) {
                    throw runtime_error("Error: Number of passwords must be at least 1");
                }
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else if (arg == "-p" || arg == "--phrase") {
            config.phrase_mode = true;
        } else if (arg == "-w" || arg == "--words") {
            if (++i < argc) {
                config.phrase_words = stoi(argv[i]);
                if (config.phrase_words < 1) {
                    throw runtime_error("Error: Number of words must be at least 1");
                }
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else if (arg == "-s" || arg == "--separator") {
            if (++i < argc) {
                config.phrase_separator = argv[i];
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else if (arg == "-d" || arg == "--dict") {
            if (++i < argc) {
                config.dict_file = argv[i];
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else if (arg == "--no-uppercase") {
            config.char_config.uppercase = false;
        } else if (arg == "--no-lowercase") {
            config.char_config.lowercase = false;
        } else if (arg == "--no-digits") {
            config.char_config.digits = false;
        } else if (arg == "--no-symbols") {
            config.char_config.symbols = false;
        } else if (arg == "--exclude-similar") {
            config.char_config.exclude_similar = true;
        } else if (arg == "--exclude") {
            if (++i < argc) {
                string excludes = argv[i];
                config.char_config.custom_excludes = vector<char>(excludes.begin(), excludes.end());
            } else {
                throw runtime_error("Error: Missing argument for " + arg);
            }
        } else {
            throw runtime_error("Error: Unknown option: " + arg);
        }
    }
    
    return config;
}

int main(int argc, char* argv[]) {
    try {
        // 初始化随机数生成器
        init_random();
        
        // 解析命令行参数
        PassConfig config = parse_args(argc, argv);
        
        // 生成密码
        for (int i = 0; i < config.count; ++i) {
            string password;
            Strength strength;
            string strength_str;
            double entropy;
            
            if (config.phrase_mode) {
                password = generate_phrase(config);
                // 计算短语密码的强度（简单估计）
                double pool_size = 26.0 + 10.0 + 32.0; // 字母+数字+符号
                entropy = log2(pow(pool_size, password.length()));
            } else {
                string char_pool = build_char_pool(config.char_config);
                password = generate_password(config);
                strength = calculate_strength(password, char_pool);
                strength_str = strength_to_string(strength);
                entropy = log2(pow(char_pool.size(), password.length()));
            }
            
            // 输出密码
            cout << setw(5) << left << (i + 1) << ": " << password;
            if (!config.phrase_mode) {
                cout << " (" << strength_str << ", " << fixed << setprecision(2) << entropy << " bits)";
            }
            cout << endl;
        }
        
        return 0;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        cerr << "Try 'pass-forge --help' for more information." << endl;
        return 1;
    }
}
