#ifndef PASSWORD_GENERATOR_H
#define PASSWORD_GENERATOR_H

#include <string>
#include <vector>
#include <random>
#include <unordered_set>

// 密码复杂度等级
enum class PasswordStrength {
    WEAK,
    MEDIUM,
    STRONG
};

// 密码生成选项结构
struct PasswordOptions {
    int length = 12;                  // 密码长度
    bool include_uppercase = true;    // 包含大写字母
    bool include_lowercase = true;    // 包含小写字母
    bool include_digits = true;       // 包含数字
    bool include_special = true;      // 包含特殊字符
    bool exclude_similar = true;      // 排除易混淆字符
    int word_count = 4;               // 单词组合密码的单词数量
    std::string word_separator = "-"; // 单词分隔符
    bool use_word_mode = false;       // 使用单词组合模式
};

class PasswordGenerator {
public:
    PasswordGenerator();
    ~PasswordGenerator();

    // 生成单个密码
    std::string generatePassword(const PasswordOptions& options);
    
    // 批量生成密码
    std::vector<std::string> generatePasswords(const PasswordOptions& options, int count);
    
    // 评估密码强度
    PasswordStrength evaluatePasswordStrength(const std::string& password, const PasswordOptions& options);
    
    // 获取强度描述字符串
    std::string getStrengthString(PasswordStrength strength);
    
    // 获取密码熵值
    double calculatePasswordEntropy(const std::string& password, const PasswordOptions& options);
    
    // 加载词典文件
    bool loadDictionary(const std::string& dictPath = "");
    
    // 排除易混淆字符
    void excludeSimilarCharacters(std::string& charSet);

private:
    // 随机数生成相关
    std::random_device rd;           // 非确定性随机数设备
    std::mt19937_64 engine;          // 梅森旋转算法引擎
    
    // 字符集
    const std::string uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
    const std::string digit_chars = "0123456789";
    const std::string special_chars = "!@#$%^&*()_+-=[]{}\\|;:'\"<>,.?/";
    const std::string similar_chars = "Il1O0S5Z2";
    
    // 词典
    std::vector<std::string> dictionary;
    
    // 内置词典
    const std::vector<std::string> default_dictionary = {
        "apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew",
        "iguana", "jaguar", "kangaroo", "leopard", "monkey", "numbat", "ocelot", "penguin",
        "quokka", "rabbit", "snake", "tiger", "unicorn", "viper", "walrus", "xenops",
        "yellow", "zebra", "azure", "bronze", "crimson", "emerald", "flame", "golden",
        "harmony", "infinity", "jasmine", "kaleidoscope", "liberty", "mystery", "nova", "oasis"
    };
    
    // 构建字符池
    std::string buildCharacterPool(const PasswordOptions& options);
    
    // 生成随机字符
    char getRandomChar(const std::string& charSet);
    
    // 生成单词组合密码
    std::string generateWordPassword(const PasswordOptions& options);
    
    // 确保密码包含所有必要的字符类型
    void ensureRequiredCharacters(std::string& password, const PasswordOptions& options, const std::string& charPool);
    
    // 打乱字符串
    void shuffleString(std::string& str);
};

#endif // PASSWORD_GENERATOR_H