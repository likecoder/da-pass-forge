#ifndef PASSGEN_H
#define PASSGEN_H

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
    std::string build_char_pool();
    
    // 强制包含各类字符
    std::string generate_with_forced_inclusion(const std::string& pool);
    
    // 从词典生成短语密码
    std::string generate_phrase_password();
    
public:
    // 构造函数
    PasswordGenerator();
    
    // 设置选项
    void set_length(int len);
    void set_uppercase(bool enabled);
    void set_lowercase(bool enabled);
    void set_numbers(bool enabled);
    void set_symbols(bool enabled);
    void set_exclude_ambiguous(bool enabled);
    void set_phrase_mode(bool enabled);
    void set_phrase_words(int count);
    void set_phrase_separator(const std::string& sep);
    
    // 生成单个密码
    std::string generate();
    
    // 批量生成密码
    std::vector<std::string> generate_batch(int count);
    
    // 计算信息熵
    double calculate_entropy(const std::string& password);
    
    // 密码强度评级
    std::string get_strength_rating(const std::string& password);
    
    // 获取字符池大小
    int get_pool_size();
};

#endif // PASSGEN_H