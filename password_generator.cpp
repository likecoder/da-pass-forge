#include "password_generator.h"
#include <algorithm>
#include <fstream>
#include <cmath>
#include <chrono>
#include <iostream>

PasswordGenerator::PasswordGenerator() : engine(rd()) {
    // 使用当前时间作为额外的种子源，增加随机性
    engine.seed(rd() ^ static_cast<unsigned long long>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    // 加载默认词典
    dictionary = default_dictionary;
}

PasswordGenerator::~PasswordGenerator() {
}

std::string PasswordGenerator::generatePassword(const PasswordOptions& options) {
    if (options.use_word_mode) {
        return generateWordPassword(options);
    }
    
    std::string charPool = buildCharacterPool(options);
    if (charPool.empty()) {
        throw std::runtime_error("字符池为空，请至少选择一种字符类型");
    }
    
    // 初始生成密码
    std::string password;
    password.reserve(options.length);
    
    for (int i = 0; i < options.length; ++i) {
        password.push_back(getRandomChar(charPool));
    }
    
    // 确保包含所有必要的字符类型
    ensureRequiredCharacters(password, options, charPool);
    
    // 最后打乱密码以确保分布均匀
    shuffleString(password);
    
    return password;
}

std::vector<std::string> PasswordGenerator::generatePasswords(const PasswordOptions& options, int count) {
    std::vector<std::string> passwords;
    passwords.reserve(count);
    
    for (int i = 0; i < count; ++i) {
        passwords.push_back(generatePassword(options));
    }
    
    return passwords;
}

PasswordStrength PasswordGenerator::evaluatePasswordStrength(const std::string& password, const PasswordOptions& options) {
    double entropy = calculatePasswordEntropy(password, options);
    
    if (entropy < 30) {
        return PasswordStrength::WEAK;
    } else if (entropy < 60) {
        return PasswordStrength::MEDIUM;
    } else {
        return PasswordStrength::STRONG;
    }
}

std::string PasswordGenerator::getStrengthString(PasswordStrength strength) {
    switch (strength) {
        case PasswordStrength::WEAK:
            return "弱";
        case PasswordStrength::MEDIUM:
            return "中";
        case PasswordStrength::STRONG:
            return "强";
        default:
            return "未知";
    }
}

double PasswordGenerator::calculatePasswordEntropy(const std::string& password, const PasswordOptions& options) {
    std::string charPool = buildCharacterPool(options);
    int charsetSize = charPool.size();
    
    if (charsetSize <= 1) {
        return 0.0;
    }
    
    // 信息熵公式: H = L * log2(N)
    // 其中L是密码长度，N是字符集大小
    return password.length() * log2(charsetSize);
}

bool PasswordGenerator::loadDictionary(const std::string& dictPath) {
    if (dictPath.empty()) {
        dictionary = default_dictionary;
        return true;
    }
    
    std::ifstream dictFile(dictPath);
    if (!dictFile.is_open()) {
        std::cerr << "无法打开词典文件: " << dictPath << std::endl;
        return false;
    }
    
    std::vector<std::string> newDictionary;
    std::string word;
    while (std::getline(dictFile, word)) {
        // 去除空白字符
        word.erase(std::remove_if(word.begin(), word.end(), ::isspace), word.end());
        if (!word.empty()) {
            newDictionary.push_back(word);
        }
    }
    
    dictFile.close();
    
    if (!newDictionary.empty()) {
        dictionary = newDictionary;
        return true;
    }
    
    return false;
}

void PasswordGenerator::excludeSimilarCharacters(std::string& charSet) {
    std::unordered_set<char> similar_set(similar_chars.begin(), similar_chars.end());
    std::string filtered;
    
    for (char c : charSet) {
        if (similar_set.find(c) == similar_set.end()) {
            filtered.push_back(c);
        }
    }
    
    charSet = filtered;
}

std::string PasswordGenerator::buildCharacterPool(const PasswordOptions& options) {
    std::string charPool;
    
    if (options.include_uppercase) {
        charPool += uppercase_chars;
    }
    if (options.include_lowercase) {
        charPool += lowercase_chars;
    }
    if (options.include_digits) {
        charPool += digit_chars;
    }
    if (options.include_special) {
        charPool += special_chars;
    }
    
    if (options.exclude_similar) {
        excludeSimilarCharacters(charPool);
    }
    
    return charPool;
}

char PasswordGenerator::getRandomChar(const std::string& charSet) {
    std::uniform_int_distribution<size_t> dist(0, charSet.size() - 1);
    return charSet[dist(engine)];
}

std::string PasswordGenerator::generateWordPassword(const PasswordOptions& options) {
    if (dictionary.empty()) {
        throw std::runtime_error("词典为空，无法生成单词组合密码");
    }
    
    if (options.word_count <= 0) {
        throw std::runtime_error("单词数量必须大于0");
    }
    
    std::string password;
    std::uniform_int_distribution<size_t> dist(0, dictionary.size() - 1);
    
    for (int i = 0; i < options.word_count; ++i) {
        if (i > 0) {
            password += options.word_separator;
        }
        
        std::string word = dictionary[dist(engine)];
        
        // 随机将部分单词首字母大写，增加安全性
        if (dist(engine) % 2 == 0 && !word.empty()) {
            word[0] = std::toupper(word[0]);
        }
        
        password += word;
    }
    
    return password;
}

void PasswordGenerator::ensureRequiredCharacters(std::string& password, const PasswordOptions& options, const std::string& charPool) {
    std::vector<std::pair<bool, std::string>> requirements;
    
    if (options.include_uppercase) {
        std::string upperPool = uppercase_chars;
        if (options.exclude_similar) {
            excludeSimilarCharacters(upperPool);
        }
        if (!upperPool.empty()) {
            requirements.push_back({false, upperPool});
        }
    }
    
    if (options.include_lowercase) {
        std::string lowerPool = lowercase_chars;
        if (options.exclude_similar) {
            excludeSimilarCharacters(lowerPool);
        }
        if (!lowerPool.empty()) {
            requirements.push_back({false, lowerPool});
        }
    }
    
    if (options.include_digits) {
        std::string digitPool = digit_chars;
        if (options.exclude_similar) {
            excludeSimilarCharacters(digitPool);
        }
        if (!digitPool.empty()) {
            requirements.push_back({false, digitPool});
        }
    }
    
    if (options.include_special) {
        std::string specialPool = special_chars;
        if (options.exclude_similar) {
            excludeSimilarCharacters(specialPool);
        }
        if (!specialPool.empty()) {
            requirements.push_back({false, specialPool});
        }
    }
    
    // 检查密码是否已经包含所有必要的字符类型
    for (char c : password) {
        for (auto& req : requirements) {
            if (!req.first && req.second.find(c) != std::string::npos) {
                req.first = true;
            }
        }
    }
    
    // 确保所有未满足的要求都得到满足
    std::uniform_int_distribution<size_t> dist(0, password.size() - 1);
    
    for (const auto& req : requirements) {
        if (!req.first && !req.second.empty()) {
            // 随机选择一个位置替换为所需字符类型
            size_t pos = dist(engine);
            password[pos] = getRandomChar(req.second);
        }
    }
}

void PasswordGenerator::shuffleString(std::string& str) {
    std::shuffle(str.begin(), str.end(), engine);
}