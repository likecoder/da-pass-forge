# pass-forge - 高安全性密码生成器

一个基于C++11的高安全性密码生成器，完全摒弃传统伪随机数生成方式，采用密码学安全随机数引擎。

## 特性

### 核心安全特性
- **密码学安全随机数**: 使用 `random_device` 作为种子初始化 `mt19937_64` (梅森旋转算法) 随机数引擎
- **真正的随机序列**: 基于硬件随机数生成器，确保不可预测性
- **安全级别**: 符合现代密码学安全标准

### 密码生成模式

#### 1. 随机密码模式 (默认)
- 支持大写字母、小写字母、数字、特殊符号的组合
- 可配置字符池，支持排除特定字符
- 强制包含机制：确保每一类选定的字符至少出现一次
- 智能过滤：可排除视觉相似字符 (0, O, 1, l, I)

#### 2. 短语密码模式
- 单词组合式密码，更易记忆
- 内置词典包含40个常用水果名称
- 支持加载外部词典文件
- 可配置单词数量和分隔符

### 密码强度评估
- 基于信息熵算法计算密码强度
- 评级标准：
  - **弱**: 熵 < 32 bits
  - **中**: 32 bits ≤ 熵 < 64 bits
  - **强**: 熵 ≥ 64 bits
- 直观显示每一个密码的强度和熵值

### 命令行功能
- 完整的命令行参数支持
- 批量生成多个密码
- 丰富的配置选项

## 安装

### 依赖
- C++11 或更高版本的编译器
- CMake 3.10 或更高版本

### 编译步骤

```bash
# 创建构建目录
mkdir build
cd build

# 配置 CMake
cmake ..

# 编译
make

# 安装 (可选)
sudo make install
```

### 直接编译 (不使用 CMake)

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -O2 -o pass-forge main.cpp
```

## 使用方法

### 基本用法

```bash
# 生成一个默认密码
./pass-forge

# 生成一个16位长度的密码
./pass-forge -l 16

# 生成5个密码
./pass-forge -c 5

# 生成16位密码并显示详细信息
./pass-forge -l 16 -v
```

### 密码配置选项

```bash
# 生成仅包含字母和数字的密码
./pass-forge --no-symbols

# 生成不包含大写字母的密码
./pass-forge --no-uppercase

# 排除易混淆字符
./pass-forge --exclude-similar

# 排除特定字符 (例如排除 'a' 和 '1')
./pass-forge --exclude "a1"
```

### 短语模式

```bash
# 使用短语模式 (4个单词)
./pass-forge -p

# 使用短语模式，5个单词
./pass-forge -p -w 5

# 使用短语模式，使用下划线作为分隔符
./pass-forge -p -s "_"

# 使用外部词典文件
./pass-forge -p -d /path/to/your/dictionary.txt
```

### 批量生成

```bash
# 生成10个16位密码
./pass-forge -l 16 -c 10

# 生成10个短语密码
./pass-forge -p -c 10
```

### 帮助

```bash
# 显示所有命令选项
./pass-forge --help

# 显示版本信息
./pass-forge --version
```

## 命令行选项

| 选项 | 描述 |
|------|------|
| `-l, --length <N>` | 密码长度 (默认: 12) |
| `-c, --count <N>` | 生成密码数量 (默认: 1) |
| `-p, --phrase` | 使用短语模式 |
| `-w, --words <N>` | 短语中的单词数量 (默认: 4) |
| `-s, --separator <STR>` | 短语分隔符 (默认: '-') |
| `-d, --dict <FILE>` | 外部词典文件路径 |
| `--no-uppercase` | 排除大写字母 |
| `--no-lowercase` | 排除小写字母 |
| `--no-digits` | 排除数字 |
| `--no-symbols` | 排除特殊符号 |
| `--exclude-similar` | 排除视觉相似字符 (0, O, 1, l, I) |
| `--exclude <CHARS>` | 排除自定义字符 |
| `-h, --help` | 显示帮助信息 |
| `-v, --version` | 显示版本信息 |

## 示例输出

### 随机密码
```bash
./pass-forge -l 16
```

输出:
```
1    : X8$kLm!PqR2#StUv (Strong, 103.81 bits)
```

### 短语密码
```bash
./pass-forge -p -w 4 -s "-"
```

输出:
```
1    : apple-banana-cherry-date
```

### 批量生成
```bash
./pass-forge -l 12 -c 3
```

输出:
```
1    : Abc123!@#$%^ (Strong, 77.86 bits)
2    : XyZ789*&()_+ (Strong, 77.86 bits)
3    : LmNoPq012345 (Medium, 55.15 bits)
```

## 安全注意事项

1. **真正的随机性**: 本程序依赖 `random_device` 提供的硬件随机数。在某些平台上，这可能退化为伪随机数。
2. **密码存储**: 生成的密码仅在终端显示，不会存储到磁盘。
3. **终端安全**: 生成的密码会出现在终端历史记录中，请谨慎处理。
4. **使用建议**: 对于重要账户，建议使用至少16位长度的强密码。

## 词典格式

外部词典文件应为文本文件，每行一个单词：

```
apple
banana
cherry
date
...
```

## 许可证

GNU General Public License v3.0

## 贡献

欢迎提交Issue和Pull Request！

## 作者

Your Name

---

**注意**: 请定期更新密码，并为不同账户使用不同的密码！
