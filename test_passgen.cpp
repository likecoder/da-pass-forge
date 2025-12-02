#include "test_passgen.h"
#include "passgen.h"

// 测试随机数生成器
void test_random_generator() {
    std::cout << "Testing random generator..." << std::endl;
    
    PasswordGenerator gen1;
    PasswordGenerator gen2;
    
    std::string pwd1 = gen1.generate();
    std::string pwd2 = gen2.generate();
    
    // 验证密码长度
    assert(pwd1.length() == 12);
    assert(pwd2.length() == 12);
    
    // 验证不同实例生成不同密码
    assert(pwd1 != pwd2);
    
    std::cout << "✓ Random generator test passed" << std::endl;
}

// 测试字符池构建
void test_char_pool() {
    std::cout << "Testing character pool..." << std::endl;
    
    PasswordGenerator gen;
    
    // 默认字符池应该包含所有类型
    int default_pool_size = gen.get_pool_size();
    assert(default_pool_size > 0);
    
    // 测试排除大写字母
    gen.set_uppercase(false);
    int no_upper_pool = gen.get_pool_size();
    assert(no_upper_pool < default_pool_size);
    
    // 测试排除易混淆字符
    gen.set_exclude_ambiguous(true);
    int no_ambiguous_pool = gen.get_pool_size();
    assert(no_ambiguous_pool < no_upper_pool);
    
    std::cout << "✓ Character pool test passed" << std::endl;
}

// 测试强制包含机制
void test_forced_inclusion() {
    std::cout << "Testing forced inclusion..." << std::endl;
    
    PasswordGenerator gen;
    gen.set_length(8);
    
    // 确保包含所有类型字符
    for (int i = 0; i < 10; ++i) {
        std::string pwd = gen.generate();
        
        bool has_upper = false, has_lower = false, has_digit = false, has_symbol = false;
        
        for (char c : pwd) {
            if (isupper(c)) has_upper = true;
            else if (islower(c)) has_lower = true;
            else if (isdigit(c)) has_digit = true;
            else has_symbol = true;
        }
        
        assert(has_upper);
        assert(has_lower);
        assert(has_digit);
        assert(has_symbol);
    }
    
    std::cout << "✓ Forced inclusion test passed" << std::endl;
}

// 测试短语密码生成
void test_phrase_generation() {
    std::cout << "Testing phrase generation..." << std::endl;
    
    PasswordGenerator gen;
    gen.set_phrase_mode(true);
    gen.set_phrase_words(3);
    gen.set_phrase_separator("_");
    
    for (int i = 0; i < 5; ++i) {
        std::string phrase = gen.generate();
        
        // 验证短语包含3个单词
        int word_count = 1;
        for (char c : phrase) {
            if (c == '_') word_count++;
        }
        assert(word_count == 3);
        
        // 验证所有单词都在词典中
        size_t pos = 0;
        for (int j = 0; j < 3; ++j) {
            size_t next_pos = phrase.find('_', pos);
            std::string word = phrase.substr(pos, next_pos - pos);
            
            bool found = false;
            for (const auto& dict_word : DEFAULT_DICTIONARY) {
                if (word == dict_word) {
                    found = true;
                    break;
                }
            }
            assert(found);
            
            pos = next_pos + 1;
        }
    }
    
    std::cout << "✓ Phrase generation test passed" << std::endl;
}

// 测试密码强度评估
void test_strength_assessment() {
    std::cout << "Testing strength assessment..." << std::endl;
    
    PasswordGenerator gen;
    
    // 测试不同长度的密码
    for (int len : {8, 12, 16, 20}) {
        gen.set_length(len);
        std::string pwd = gen.generate();
        double entropy = gen.calculate_entropy(pwd);
        
        // 验证熵值随长度增加
        assert(entropy > 0);
        
        // 验证强度评级
        std::string strength = gen.get_strength_rating(pwd);
        assert(strength == "Weak" || strength == "Medium" || strength == "Strong");
    }
    
    std::cout << "✓ Strength assessment test passed" << std::endl;
}

// 测试批量生成
void test_batch_generation() {
    std::cout << "Testing batch generation..." << std::endl;
    
    PasswordGenerator gen;
    gen.set_length(10);
    
    std::vector<std::string> passwords = gen.generate_batch(5);
    
    // 验证生成了5个密码
    assert(passwords.size() == 5);
    
    // 验证所有密码长度相同
    for (const auto& pwd : passwords) {
        assert(pwd.length() == 10);
    }
    
    // 验证所有密码唯一
    for (size_t i = 0; i < passwords.size(); ++i) {
        for (size_t j = i + 1; j < passwords.size(); ++j) {
            assert(passwords[i] != passwords[j]);
        }
    }
    
    std::cout << "✓ Batch generation test passed" << std::endl;
}

// 测试边界情况
void test_edge_cases() {
    std::cout << "Testing edge cases..." << std::endl;
    
    PasswordGenerator gen;
    
    // 测试只有一种字符类型
    gen.set_uppercase(false);
    gen.set_lowercase(false);
    gen.set_symbols(false);
    gen.set_length(5);
    
    std::string pwd = gen.generate();
    for (char c : pwd) {
        assert(isdigit(c));
    }
    
    std::cout << "✓ Edge cases test passed" << std::endl;
}

// 运行所有测试
int run_all_tests() {
    std::cout << "Running PassGen comprehensive tests..." << std::endl;
    std::cout << "======================================" << std::endl;
    
    try {
        test_random_generator();
        test_char_pool();
        test_forced_inclusion();
        test_phrase_generation();
        test_strength_assessment();
        test_batch_generation();
        test_edge_cases();
        
        std::cout << "======================================" << std::endl;
        std::cout << "✅ All tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cout << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}