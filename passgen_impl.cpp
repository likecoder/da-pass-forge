#include "passgen.h"

// 构造函数
PasswordGenerator::PasswordGenerator() : rng(rd()) {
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

// 构建字符池
std::string PasswordGenerator::build_char_pool() {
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
std::string PasswordGenerator::generate_with_forced_inclusion(const std::string& pool) {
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
std::string PasswordGenerator::generate_phrase_password() {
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

// 设置选项
void PasswordGenerator::set_length(int len) {
    if (len < 1) {
        throw std::invalid_argument("Password length must be at least 1");
    }
    length = len;
}

void PasswordGenerator::set_uppercase(bool enabled) {
    use_uppercase = enabled;
}

void PasswordGenerator::set_lowercase(bool enabled) {
    use_lowercase = enabled;
}

void PasswordGenerator::set_numbers(bool enabled) {
    use_numbers = enabled;
}

void PasswordGenerator::set_symbols(bool enabled) {
    use_symbols = enabled;
}

void PasswordGenerator::set_exclude_ambiguous(bool enabled) {
    exclude_ambiguous = enabled;
}

void PasswordGenerator::set_phrase_mode(bool enabled) {
    phrase_mode = enabled;
}

void PasswordGenerator::set_phrase_words(int count) {
    if (count < 1) {
        throw std::invalid_argument("Phrase word count must be at least 1");
    }
    phrase_words = count;
}

void PasswordGenerator::set_phrase_separator(const std::string& sep) {
    phrase_separator = sep;
}

// 生成单个密码
std::string PasswordGenerator::generate() {
    if (phrase_mode) {
        return generate_phrase_password();
    }
    
    std::string pool = build_char_pool();
    return generate_with_forced_inclusion(pool);
}

// 批量生成密码
std::vector<std::string> PasswordGenerator::generate_batch(int count) {
    std::vector<std::string> passwords;
    for (int i = 0; i < count; ++i) {
        passwords.push_back(generate());
    }
    return passwords;
}

// 计算信息熵
double PasswordGenerator::calculate_entropy(const std::string& password) {
    std::string pool = build_char_pool();
    int pool_size = pool.size();
    
    if (pool_size <= 1) {
        return 0.0;
    }
    
    return password.length() * log2(pool_size);
}

// 密码强度评级
std::string PasswordGenerator::get_strength_rating(const std::string& password) {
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
int PasswordGenerator::get_pool_size() {
    return build_char_pool().size();
}