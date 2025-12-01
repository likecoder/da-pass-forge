#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <iterator>
#include <fstream>
#include <sstream>
#include <cmath>
#include <getopt.h>
#include <stdexcept>

using namespace std;

// 密码生成器类
class PasswordGenerator {
private:
    // 随机数引擎和设备
    random_device rd;
    mt19937_64 rng;
    
    // 字符集
    string uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
    string digit_chars = "0123456789";
    string special_chars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    string ambiguous_chars = "0O1lI";
    
    // 内置词典
    vector<string> builtin_dict = {
        "apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew",
        "kiwi", "lemon", "mango", "nectarine", "orange", "peach", "pear", "pineapple",
        "quince", "raspberry", "strawberry", "tangerine", "watermelon", "avocado",
        "blueberry", "coconut", "dragonfruit", "elderflower", "blackberry", "cranberry"
    };
    
    // 过滤易混淆字符
    string filter_ambiguous(const string& chars) {
        string result;
        for (char c : chars) {
            if (ambiguous_chars.find(c) == string::npos) {
                result += c;
            }
        }
        return result;
    }
    
    // 从字符集中随机选择一个字符
    char random_char(const string& chars) {
        uniform_int_distribution<int> dist(0, chars.size() - 1);
        return chars[dist(rng)];
    }
    
    // 从向量中随机选择一个元素
    template<typename T>
    T random_element(const vector<T>& vec) {
        uniform_int_distribution<int> dist(0, vec.size() - 1);
        return vec[dist(rng)];
    }
    
public:
    // 构造函数
    PasswordGenerator() : rng(rd()) {}
    
    // 生成随机密码
    string generate_random_password(int length, bool include_uppercase, bool include_lowercase,
                                   bool include_digits, bool include_special, bool exclude_ambiguous) {
        // 构建字符池
        string char_pool;
        if (include_uppercase) {
            char_pool += exclude_ambiguous ? filter_ambiguous(uppercase_chars) : uppercase_chars;
        }
        if (include_lowercase) {
            char_pool += exclude_ambiguous ? filter_ambiguous(lowercase_chars) : lowercase_chars;
        }
        if (include_digits) {
            char_pool += exclude_ambiguous ? filter_ambiguous(digit_chars) : digit_chars;
        }
        if (include_special) {
            char_pool += special_chars;
        }
        
        if (char_pool.empty()) {
            throw invalid_argument("No character types selected");
        }
        
        // 确保至少包含每种选定类型的一个字符
        string password;
        vector<string> selected_types;
        
        if (include_uppercase) {
            string chars = exclude_ambiguous ? filter_ambiguous(uppercase_chars) : uppercase_chars;
            password += random_char(chars);
            selected_types.push_back(chars);
        }
        if (include_lowercase) {
            string chars = exclude_ambiguous ? filter_ambiguous(lowercase_chars) : lowercase_chars;
            password += random_char(chars);
            selected_types.push_back(chars);
        }
        if (include_digits) {
            string chars = exclude_ambiguous ? filter_ambiguous(digit_chars) : digit_chars;
            password += random_char(chars);
            selected_types.push_back(chars);
        }
        if (include_special) {
            password += random_char(special_chars);
            selected_types.push_back(special_chars);
        }
        
        // 填充剩余长度
        for (int i = password.size(); i < length; ++i) {
            if (selected_types.size() > 1) {
                string chars = random_element(selected_types);
                password += random_char(chars);
            } else {
                password += random_char(char_pool);
            }
        }
        
        // 打乱密码顺序
        shuffle(password.begin(), password.end(), rng);
        
        return password;
    }
    
    // 生成短语密码
    string generate_passphrase(int word_count, const string& separator, bool capitalize, bool use_external_dict, const string& dict_path) {
        vector<string> dict = builtin_dict;
        
        // 加载外部词典
        if (use_external_dict) {
            ifstream file(dict_path);
            if (!file.is_open()) {
                throw runtime_error("Failed to open dictionary file");
            }
            
            dict.clear();
            string word;
            while (getline(file, word)) {
                // 去除空白字符
                word.erase(remove_if(word.begin(), word.end(), ::isspace), word.end());
                if (!word.empty()) {
                    dict.push_back(word);
                }
            }
            
            if (dict.empty()) {
                throw runtime_error("Dictionary file is empty");
            }
        }
        
        if (dict.size() < word_count) {
            throw runtime_error("Dictionary doesn't have enough words");
        }
        
        // 随机选择单词
        vector<string> selected_words;
        vector<string> temp_dict = dict;
        
        for (int i = 0; i < word_count; ++i) {
            int index = uniform_int_distribution<int>(0, temp_dict.size() - 1)(rng);
            selected_words.push_back(temp_dict[index]);
            temp_dict.erase(temp_dict.begin() + index);
        }
        
        // 首字母大写
        if (capitalize) {
            for (string& word : selected_words) {
                if (!word.empty()) {
                    word[0] = toupper(word[0]);
                }
            }
        }
        
        // 连接单词
        string passphrase;
        for (int i = 0; i < selected_words.size(); ++i) {
            if (i > 0) {
                passphrase += separator;
            }
            passphrase += selected_words[i];
        }
        
        return passphrase;
    }
    
    // 评估密码强度
    string evaluate_strength(const string& password, bool is_passphrase = false) {
        // 计算信息熵
        double entropy;
        if (is_passphrase) {
            // 短语密码的熵计算
            int word_count = count(password.begin(), password.end(), ' ') + 1;
            // 假设平均每个单词有20个可能的选择（实际应根据词典大小调整）
            entropy = word_count * log2(20);
        } else {
            // 随机密码的熵计算
            int charset_size = 0;
            bool has_upper = false, has_lower = false, has_digit = false, has_special = false;
            
            for (char c : password) {
                if (isupper(c)) has_upper = true;
                else if (islower(c)) has_lower = true;
                else if (isdigit(c)) has_digit = true;
                else has_special = true;
            }
            
            if (has_upper) charset_size += 26;
            if (has_lower) charset_size += 26;
            if (has_digit) charset_size += 10;
            if (has_special) charset_size += 32; // 常见特殊字符数量
            
            entropy = password.size() * log2(charset_size);
        }
        
        // 根据熵值评级
        if (entropy < 40) {
            return "Weak";
        } else if (entropy < 80) {
            return "Medium";
        } else {
            return "Strong";
        }
    }
};

// 显示帮助信息
void show_help() {
    cout << "Password Forge - High Security Password Generator" << endl;
    cout << "Usage: passforge [options]" << endl;
    cout << endl;
    cout << "Options:" << endl;
    cout << "  -h, --help              Show this help message" << endl;
    cout << "  -l, --length N          Password length (default: 12)" << endl;
    cout << "  -n, --number N          Number of passwords to generate (default: 1)" << endl;
    cout << "  -u, --uppercase         Include uppercase letters (A-Z)" << endl;
    cout << "  -l, --lowercase         Include lowercase letters (a-z)" << endl;
    cout << "  -d, --digits            Include digits (0-9)" << endl;
    cout << "  -s, --special           Include special characters" << endl;
    cout << "  -e, --exclude-ambiguous Exclude ambiguous characters (0, O, 1, l, I)" << endl;
    cout << "  -p, --passphrase        Generate passphrase instead of random password" << endl;
    cout << "  -w, --words N           Number of words in passphrase (default: 4)" << endl;
    cout << "  -S, --separator STR     Separator for passphrase words (default: '-')" << endl;
    cout << "  -c, --capitalize        Capitalize first letter of each word in passphrase" << endl;
    cout << "  -D, --dict PATH         Use external dictionary file" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  Generate 5 random passwords of length 16 with all character types: " << endl;
    cout << "    passforge -l 16 -n 5 -u -l -d -s" << endl;
    cout << endl;
    cout << "  Generate a passphrase with 5 words: " << endl;
    cout << "    passforge -p -w 5" << endl;
    cout << endl;
    cout << "  Generate a passphrase with custom separator and capitalization: " << endl;
    cout << "    passforge -p -w 4 -S '_' -c" << endl;
}

int main(int argc, char* argv[]) {
    // 默认参数
    int length = 12;
    int number = 1;
    bool include_uppercase = true;
    bool include_lowercase = true;
    bool include_digits = true;
    bool include_special = false;
    bool exclude_ambiguous = false;
    bool generate_passphrase = false;
    int word_count = 4;
    string separator = "-";
    bool capitalize = false;
    bool use_external_dict = false;
    string dict_path;
    
    // 长选项
    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"length", required_argument, 0, 'l'},
        {"number", required_argument, 0, 'n'},
        {"uppercase", no_argument, 0, 'u'},
        {"lowercase", no_argument, 0, 'L'},
        {"digits", no_argument, 0, 'd'},
        {"special", no_argument, 0, 's'},
        {"exclude-ambiguous", no_argument, 0, 'e'},
        {"passphrase", no_argument, 0, 'p'},
        {"words", required_argument, 0, 'w'},
        {"separator", required_argument, 0, 'S'},
        {"capitalize", no_argument, 0, 'c'},
        {"dict", required_argument, 0, 'D'},
        {0, 0, 0, 0}
    };
    
    // 解析命令行参数
    int opt, opt_index = 0;
    while ((opt = getopt_long(argc, argv, "hl:n:uLdsepw:S:cD:", long_options, &opt_index)) != -1) {
        switch (opt) {
            case 'h':
                show_help();
                return 0;
            case 'l':
                length = stoi(optarg);
                if (length < 1) {
                    cerr << "Error: Password length must be at least 1" << endl;
                    return 1;
                }
                break;
            case 'n':
                number = stoi(optarg);
                if (number < 1) {
                    cerr << "Error: Number of passwords must be at least 1" << endl;
                    return 1;
                }
                break;
            case 'u':
                include_uppercase = true;
                break;
            case 'L':
                include_lowercase = true;
                break;
            case 'd':
                include_digits = true;
                break;
            case 's':
                include_special = true;
                break;
            case 'e':
                exclude_ambiguous = true;
                break;
            case 'p':
                generate_passphrase = true;
                break;
            case 'w':
                word_count = stoi(optarg);
                if (word_count < 1) {
                    cerr << "Error: Number of words must be at least 1" << endl;
                    return 1;
                }
                break;
            case 'S':
                separator = optarg;
                break;
            case 'c':
                capitalize = true;
                break;
            case 'D':
                use_external_dict = true;
                dict_path = optarg;
                break;
            default:
                show_help();
                return 1;
        }
    }
    
    try {
        PasswordGenerator generator;
        
        for (int i = 0; i < number; ++i) {
            string password;
            if (generate_passphrase) {
                password = generator.generate_passphrase(word_count, separator, capitalize, use_external_dict, dict_path);
            } else {
                // 确保密码长度至少等于选定的字符类型数量
                int min_length = 0;
                if (include_uppercase) min_length++;
                if (include_lowercase) min_length++;
                if (include_digits) min_length++;
                if (include_special) min_length++;
                
                if (length < min_length) {
                    cerr << "Error: Password length must be at least " << min_length << " to include all selected character types" << endl;
                    return 1;
                }
                
                password = generator.generate_random_password(length, include_uppercase, include_lowercase, include_digits, include_special, exclude_ambiguous);
            }
            
            string strength = generator.evaluate_strength(password, generate_passphrase);
            cout << "Password " << (i+1) << ": " << password << " (Strength: " << strength << ")" << endl;
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
