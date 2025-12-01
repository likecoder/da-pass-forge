#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <fstream>
#include <iterator>
#include <cctype>
#include <cmath>
#include <getopt.h>
#include <stdexcept>

// 定义字符集
const std::string UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const std::string NUMBERS = "0123456789";
const std::string SYMBOLS = "!@#$%^&*()_+-=[]{}|;:,.<>?";
const std::string CONFUSING_CHARS = "0O1lI";

// 密码生成器类
class PasswordGenerator {
public:
    PasswordGenerator() {
        // 使用非确定性随机数设备作为种子
        std::random_device rd;
        // 初始化梅森旋转算法引擎
        engine.seed(rd());
    }

    // 设置密码长度
    void setLength(int len) {
        if (len < 1) {
            throw std::invalid_argument("密码长度必须大于0");
        }
        length = len;
    }

    // 设置字符选项
    void setCharOptions(bool upper, bool lower, bool num, bool sym) {
        includeUppercase = upper;
        includeLowercase = lower;
        includeNumbers = num;
        includeSymbols = sym;
    }

    // 设置是否过滤易混淆字符
    void setFilterConfusing(bool filter) {
        filterConfusing = filter;
    }

    // 设置短语密码选项
    void setPhraseOptions(int wordCount, const std::string& separator, const std::string& dictPath) {
        phraseWordCount = wordCount;
        phraseSeparator = separator;
        loadDictionary(dictPath);
    }

    // 生成单个密码
    std::string generatePassword(bool isPhrase = false) {
        if (isPhrase) {
            return generatePhrasePassword();
        } else {
            return generateRandomPassword();
        }
    }

    // 生成多个密码
    std::vector<std::string> generateBatch(int count, bool isPhrase = false) {
        std::vector<std::string> passwords;
        for (int i = 0; i < count; ++i) {
            passwords.push_back(generatePassword(isPhrase));
        }
        return passwords;
    }

    // 密码强度评估
    std::string evaluateStrength(const std::string& password) {
        double entropy = calculateEntropy(password);
        if (entropy < 28) {
            return "弱";
        } else if (entropy < 50) {
            return "中";
        } else {
            return "强";
        }
    }

    // 计算密码熵
    double calculateEntropy(const std::string& password) {
        int charsetSize = getCharsetSize(password);
        return password.length() * log2(charsetSize);
    }

private:
    std::mt19937_64 engine; // 梅森旋转算法引擎
    int length = 12; // 默认密码长度
    bool includeUppercase = true;
    bool includeLowercase = true;
    bool includeNumbers = true;
    bool includeSymbols = true;
    bool filterConfusing = false;

    // 短语密码相关
    int phraseWordCount = 4;
    std::string phraseSeparator = "-";
    std::vector<std::string> dictionary;

    // 构建字符池
    std::string buildCharPool() {
        std::string pool;
        if (includeUppercase) {
            pool += UPPERCASE;
        }
        if (includeLowercase) {
            pool += LOWERCASE;
        }
        if (includeNumbers) {
            pool += NUMBERS;
        }
        if (includeSymbols) {
            pool += SYMBOLS;
        }

        // 过滤易混淆字符
        if (filterConfusing) {
            std::string filtered;
            for (char c : pool) {
                if (CONFUSING_CHARS.find(c) == std::string::npos) {
                    filtered += c;
                }
            }
            pool = filtered;
        }

        if (pool.empty()) {
            throw std::runtime_error("字符池为空，请至少选择一种字符类型");
        }

        return pool;
    }

    // 生成随机密码
    std::string generateRandomPassword() {
        std::string pool = buildCharPool();
        std::string password;

        // 确保至少包含每种选定的字符类型中的一个
        std::vector<char> requiredChars;
        if (includeUppercase) {
            requiredChars.push_back(getRandomCharFromSet(UPPERCASE));
        }
        if (includeLowercase) {
            requiredChars.push_back(getRandomCharFromSet(LOWERCASE));
        }
        if (includeNumbers) {
            requiredChars.push_back(getRandomCharFromSet(NUMBERS));
        }
        if (includeSymbols) {
            requiredChars.push_back(getRandomCharFromSet(SYMBOLS));
        }

        // 检查密码长度是否足够容纳所有必需字符
        if (length < requiredChars.size()) {
            throw std::invalid_argument("密码长度不足以容纳所有必需的字符类型");
        }

        // 添加必需字符
        password.reserve(length);
        for (char c : requiredChars) {
            password += c;
        }

        // 填充剩余字符
        for (int i = password.size(); i < length; ++i) {
            password += getRandomCharFromSet(pool);
        }

        // 打乱密码顺序
        std::shuffle(password.begin(), password.end(), engine);

        return password;
    }

    // 从指定字符集中获取随机字符
    char getRandomCharFromSet(const std::string& charSet) {
        std::uniform_int_distribution<> dist(0, charSet.size() - 1);
        return charSet[dist(engine)];
    }

    // 加载词典
    void loadDictionary(const std::string& dictPath) {
        std::ifstream file(dictPath);
        if (!file.is_open()) {
            throw std::runtime_error("无法打开词典文件: " + dictPath);
        }

        std::string word;
        while (std::getline(file, word)) {
            // 过滤空行和太短的单词
            if (word.length() >= 3) {
                dictionary.push_back(word);
            }
        }

        if (dictionary.empty()) {
            throw std::runtime_error("词典为空");
        }
    }

    // 生成短语密码
    std::string generatePhrasePassword() {
        if (dictionary.empty()) {
            throw std::runtime_error("未加载词典，请先设置词典路径");
        }

        std::string password;
        for (int i = 0; i < phraseWordCount; ++i) {
            if (i > 0) {
                password += phraseSeparator;
            }
            password += getRandomWord();
        }

        return password;
    }

    // 获取随机单词
    std::string getRandomWord() {
        std::uniform_int_distribution<> dist(0, dictionary.size() - 1);
        return dictionary[dist(engine)];
    }

    // 获取字符集大小
    int getCharsetSize(const std::string& password) {
        bool hasUpper = false, hasLower = false, hasNum = false, hasSym = false;

        for (char c : password) {
            if (std::isupper(c)) {
                hasUpper = true;
            } else if (std::islower(c)) {
                hasLower = true;
            } else if (std::isdigit(c)) {
                hasNum = true;
            } else {
                hasSym = true;
            }
        }

        int size = 0;
        if (hasUpper) size += 26;
        if (hasLower) size += 26;
        if (hasNum) size += 10;
        if (hasSym) size += 32; // 常见特殊符号数量

        return size;
    }
};

// 显示帮助信息
void showHelp() {
    std::cout << "密码生成器使用说明:\n";
    std::cout << "  -l, --length <长度>    设置密码长度 (默认: 12)\n";
    std::cout << "  -u, --uppercase         包含大写字母 (默认: 启用)\n";
    std::cout << "  -U, --no-uppercase      不包含大写字母\n";
    std::cout << "  -l, --lowercase         包含小写字母 (默认: 启用)\n";
    std::cout << "  -L, --no-lowercase      不包含小写字母\n";
    std::cout << "  -n, --numbers           包含数字 (默认: 启用)\n";
    std::cout << "  -N, --no-numbers        不包含数字\n";
    std::cout << "  -s, --symbols           包含特殊符号 (默认: 启用)\n";
    std::cout << "  -S, --no-symbols        不包含特殊符号\n";
    std::cout << "  -f, --filter            过滤易混淆字符 (0, O, 1, l, I)\n";
    std::cout << "  -p, --phrase            生成短语密码\n";
    std::cout << "  -w, --words <数量>     短语密码中的单词数量 (默认: 4)\n";
    std::cout << "  -d, --dict <路径>       词典文件路径 (短语密码模式必需)\n";
    std::cout << "  -b, --batch <数量>      批量生成密码的数量 (默认: 1)\n";
    std::cout << "  -h, --help              显示此帮助信息\n";
    std::cout << "\n示例:\n";
    std::cout << "  生成单个16位密码: pass_generator -l 16\n";
    std::cout << "  生成10个包含大小写字母和数字的密码: pass_generator -s -b 10\n";
    std::cout << "  生成短语密码: pass_generator -p -d /usr/share/dict/words\n";
}

int main(int argc, char* argv[]) {
    try {
        PasswordGenerator generator;
        bool isPhrase = false;
        int batchCount = 1;
        std::string dictPath;
        int wordCount = 4;

        // 命令行参数解析
        int opt;
        const char* shortOpts = "l:uUlLnN sS f p w:d: b:h";
        const struct option longOpts[] = {
            {"length", required_argument, nullptr, 'l'},
            {"uppercase", no_argument, nullptr, 'u'},
            {"no-uppercase", no_argument, nullptr, 'U'},
            {"lowercase", no_argument, nullptr, 'l'},
            {"no-lowercase", no_argument, nullptr, 'L'},
            {"numbers", no_argument, nullptr, 'n'},
            {"no-numbers", no_argument, nullptr, 'N'},
            {"symbols", no_argument, nullptr, 's'},
            {"no-symbols", no_argument, nullptr, 'S'},
            {"filter", no_argument, nullptr, 'f'},
            {"phrase", no_argument, nullptr, 'p'},
            {"words", required_argument, nullptr, 'w'},
            {"dict", required_argument, nullptr, 'd'},
            {"batch", required_argument, nullptr, 'b'},
            {"help", no_argument, nullptr, 'h'},
            {nullptr, 0, nullptr, 0}
        };

        bool hasUpper = true, hasLower = true, hasNum = true, hasSym = true;

        while ((opt = getopt_long(argc, argv, shortOpts, longOpts, nullptr)) != -1) {
            switch (opt) {
                case 'l':
                    generator.setLength(std::stoi(optarg));
                    break;
                case 'u':
                    hasUpper = true;
                    break;
                case 'U':
                    hasUpper = false;
                    break;
                case 'L':
                    hasLower = false;
                    break;
                case 'n':
                    hasNum = true;
                    break;
                case 'N':
                    hasNum = false;
                    break;
                case 's':
                    hasSym = true;
                    break;
                case 'S':
                    hasSym = false;
                    break;
                case 'f':
                    generator.setFilterConfusing(true);
                    break;
                case 'p':
                    isPhrase = true;
                    break;
                case 'w':
                    wordCount = std::stoi(optarg);
                    break;
                case 'd':
                    dictPath = optarg;
                    break;
                case 'b':
                    batchCount = std::stoi(optarg);
                    break;
                case 'h':
                    showHelp();
                    return 0;
                default:
                    showHelp();
                    return 1;
            }
        }

        // 设置字符选项
        generator.setCharOptions(hasUpper, hasLower, hasNum, hasSym);

        // 如果是短语密码模式，设置短语选项
        if (isPhrase) {
            if (dictPath.empty()) {
                std::cerr << "错误: 短语密码模式需要指定词典文件路径\n";
                showHelp();
                return 1;
            }
            generator.setPhraseOptions(wordCount, "-", dictPath);
        }

        // 生成密码
        std::vector<std::string> passwords = generator.generateBatch(batchCount, isPhrase);

        // 输出密码及强度评估
        std::cout << "生成的密码:\n";
        for (int i = 0; i < passwords.size(); ++i) {
            std::string strength = generator.evaluateStrength(passwords[i]);
            std::cout << i + 1 << ". " << passwords[i] << " (强度: " << strength << ")\n";
        }

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}
