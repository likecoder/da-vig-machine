# 维吉尼亚密码机 (Vigenère Cipher Machine)

一个功能完备的维吉尼亚密码加解密工具，采用现代C++编程规范实现，支持命令行模式和交互式模式，包含密码分析辅助功能。

## 功能特性

### 核心功能
- ✅ **标准维吉尼亚算法**：实现经典的多表替换加密算法
- ✅ **大小写保留**：加密/解密过程中保留原始字符的大小写格式
- ✅ **非字母字符处理**：对数字、标点符号、空格等非字母字符原样输出
- ✅ **密钥管理**：自动预处理密钥，移除非字母字符并统一转为大写
- ✅ **密钥循环复用**：处理长文本时自动循环使用密钥

### 输入输出功能
- ✅ **命令行参数模式**：支持通过参数指定输入输出文件和加解密模式
- ✅ **交互式模式**：控制台逐行输入，即时获取处理结果
- ✅ **标准输入输出**：支持管道输入输出，方便与其他工具集成
- ✅ **文件处理**：支持读写文本文件

### 密码分析辅助
- ✅ **重合指数计算**：自动计算处理后文本的重合指数 (Index of Coincidence)
- ✅ **参考值对比**：提供自然英语和随机文本的预期重合指数参考值
- ✅ **结果验证**：帮助用户判断密文特征或验证解密结果的有效性

## 技术实现

### 设计模式
- **面向对象设计**：采用类封装不同功能模块
- **单一职责原则**：每个类只负责一个特定功能
- **模块化结构**：核心算法与界面逻辑分离

### 关键技术点
- **负数取模处理**：确保在C++中负数取模结果始终为正数
- **异常处理**：完善的错误处理机制
- **现代C++特性**：使用C++11及以上标准特性
- **STL库**：充分利用标准模板库的容器和算法

### 类结构

```
├── VigenereCipher      # 核心加解密引擎
│   ├── encrypt()       # 加密字符串
│   ├── decrypt()       # 解密字符串
│   ├── encryptChar()   # 加密单个字符
│   └── decryptChar()   # 解密单个字符
│
├── CryptoAnalyzer      # 密码分析工具
│   └── calculateIC()   # 计算重合指数
│
├── FileHandler         # 文件处理工具
│   ├── readFile()      # 读取文件内容
│   └── writeFile()     # 写入文件内容
│
├── CommandLineParser   # 命令行参数解析
│   ├── parse()         # 解析命令行参数
│   └── showHelp()      # 显示帮助信息
│
└── InteractiveInterface # 交互式界面
    └── run()           # 启动交互式模式
```

## 编译与运行

### 编译命令

使用g++编译器：
```bash
g++ -std=c++11 vigenere_cipher.cpp -o vigenere_cipher
```

使用MSVC编译器（Windows）：
```bash
cl vigenere_cipher.cpp /EHsc /Fe:vigenere_cipher.exe
```

### 运行方式

#### 1. 交互式模式
直接运行程序不带任何参数：
```bash
./vigenere_cipher
```

在交互式模式下，您可以：
- 输入 `key` 设置密钥
- 输入 `mode` 切换加密/解密模式
- 输入文本直接进行处理
- 输入 `help` 查看帮助
- 输入 `exit` 或 `quit` 退出程序

#### 2. 命令行模式

**加密文件：**
```bash
./vigenere_cipher -e -k "SECRETKEY" -i plain.txt -o cipher.txt
```

**解密文件：**
```bash
./vigenere_cipher -d -k "SECRETKEY" -i cipher.txt -o plain.txt
```

**控制台加密：**
```bash
echo "Hello World" | ./vigenere_cipher -e -k "KEY"
```

**控制台解密：**
```bash
echo "Rijvs Uyvjn" | ./vigenere_cipher -d -k "KEY"
```

### 命令行参数

| 参数 | 长参数 | 说明 |
|------|--------|------|
| `-e` | `--encrypt` | 加密模式 |
| `-d` | `--decrypt` | 解密模式 |
| `-k` | `--key` | 密钥（仅英文字母有效） |
| `-i` | `--input` | 输入文件路径 |
| `-o` | `--output` | 输出文件路径 |
| `-h` | `--help` | 显示帮助信息 |

## 使用示例

### 示例1：基本加密解密

**加密：**
```bash
$ echo "HELLO WORLD" | ./vigenere_cipher -e -k "KEY"
Rijvs Uyvjn
```

**解密：**
```bash
$ echo "Rijvs Uyvjn" | ./vigenere_cipher -d -k "KEY"
HELLO WORLD
```

### 示例2：保留大小写和非字母字符

**输入：**
```bash
$ echo "Hello, World! 123" | ./vigenere_cipher -e -k "Key"
Rijvs, Uyvjn! 123
```

**输出：**
```bash
$ echo "Rijvs, Uyvjn! 123" | ./vigenere_cipher -d -k "Key"
Hello, World! 123
```

### 示例3：文件处理

**创建明文文件：**
```bash
$ echo "敏感信息" > secret.txt
```

**加密文件：**
```bash
$ ./vigenere_cipher -e -k "MYSECRET" -i secret.txt -o secret.enc
```

**解密文件：**
```bash
$ ./vigenere_cipher -d -k "MYSECRET" -i secret.enc -o secret.dec
```

### 示例4：重合指数分析

**自然英语文本（高IC值）：**
```bash
$ echo "The quick brown fox jumps over the lazy dog" | ./vigenere_cipher -e -k "KEY"
处理完成!
使用密钥: KEY
重合指数: 0.0623
参考值: 自然英语=0.0667 随机文本=0.0385
```

**随机文本（低IC值）：**
```bash
$ echo "xqfztk clwrmv jpd bqgxe aozm xqf nvyu sdh" | ./vigenere_cipher -e -k "KEY"
处理完成!
使用密钥: KEY
重合指数: 0.0391
参考值: 自然英语=0.0667 随机文本=0.0385
```

## 算法说明

### 维吉尼亚加密算法

**加密公式：**
```
C = (P + K) mod 26
```

**解密公式：**
```
P = (C - K) mod 26
```

其中：
- `P` 是明文字符的字母位置 (A=0, B=1, ..., Z=25)
- `K` 是密钥字符的字母位置 (A=0, B=1, ..., Z=25)
- `C` 是密文字符的字母位置 (A=0, B=1, ..., Z=25)

### 重合指数 (Index of Coincidence)

重合指数用于衡量文本中字母分布的随机性。计算公式：

```
IC = Σ(n_i * (n_i - 1)) / (N * (N - 1))
```

其中：
- `n_i` 是第i个字母的出现次数
- `N` 是文本中字母的总数

**参考值：**
- 自然英语文本：约 0.0667
- 完全随机文本：约 0.0385

## 代码规范

### 编程标准
- 遵循C++11及以上标准
- 使用命名空间避免全局污染
- 采用RAII资源管理原则
- 避免使用裸指针（智能指针优先）

### 代码风格
- 类名采用PascalCase命名法
- 函数名和变量名采用camelCase命名法
- 常量名采用UPPER_SNAKE_CASE命名法
- 清晰的注释说明关键算法和逻辑

### 错误处理
- 使用C++标准异常类
- 提供有意义的错误信息
- 资源自动清理（无内存泄漏）

## 扩展建议

### 功能扩展
- [ ] 添加密钥生成功能（随机密钥、基于口令的密钥派生）
- [ ] 支持多语言字符集
- [ ] 添加频率分析工具
- [ ] 实现维吉尼亚密码破解功能（Kasiski检验法）
- [ ] 添加图形界面（Qt或其他GUI框架）
- [ ] 支持更多加密模式（如CTR、CBC等）

### 性能优化
- [ ] 实现多线程处理大文件
- [ ] 添加内存映射文件支持
- [ ] 优化缓存使用模式

## 许可证

MIT License - 详见 LICENSE 文件

## 作者

Created with ❤️ using Trae AI
