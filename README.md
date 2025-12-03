# Vigenere Cipher Machine

一个功能完备的命令行维吉尼亚密码机程序，支持标准的加解密逻辑、密钥管理和密码分析辅助功能。

## 功能特性

### 1. 核心加解密引擎
- 采用标准的维吉尼亚算法公式进行计算
- 正确处理C++中负数取模的情况
- 仅对英文字母进行加密和解密操作
- 保留原始字符的大小写格式
- 非英文字母字符原样输出

### 2. 密钥管理模块
- 自动移除密钥中的空格、数字及标点符号
- 仅保留英文字母并转换为大写
- 处理长文本时实现密钥的循环复用
- 确保密钥字符与明文字符精准对齐

### 3. 输入输出与用户交互
- 支持通过命令行参数指定输入文件、输出文件和操作模式
- 未提供命令行参数时自动进入交互式模式
- 交互式模式下允许逐行输入文本并即时获取处理结果
- 支持从文件读取输入和将结果写入文件

### 4. 密码分析辅助功能
- 计算并输出文本的重合指数(Index of Coincidence)
- 帮助判断密文特征或验证解密结果的有效性

## 技术实现

### 项目结构
```
vigenere_cipher/
├── src/
│   ├── main.cpp          # 主函数，负责解析命令行参数和调用其他模块
│   ├── vigenere_cipher.h # 维吉尼亚密码核心算法类声明
│   ├── vigenere_cipher.cpp # 维吉尼亚密码核心算法实现
│   ├── crypto_analyzer.h # 密码分析辅助功能类声明
│   ├── crypto_analyzer.cpp # 密码分析辅助功能实现
│   ├── io_handler.h      # 输入输出处理类声明
│   └── io_handler.cpp    # 输入输出处理实现
├── CMakeLists.txt        # CMake构建配置
└── README.md             # 项目说明文档
```

### 类设计

#### VigenereCipher类
- 封装维吉尼亚密码的核心加解密逻辑
- 提供密钥预处理功能
- 支持加密和解密操作

#### CryptoAnalyzer类
- 提供密码分析辅助功能
- 计算文本的重合指数

#### IOHandler类
- 处理文件输入输出
- 实现交互式模式

## 构建与安装

### 构建项目
```bash
mkdir build
cd build
cmake ..
make
```

### 安装程序
```bash
sudo make install
```

## 使用指南

### 命令行模式

#### 基本语法
```bash
vigenere_cipher [options]
```

#### 选项说明
- `-h, --help`：显示帮助信息
- `-e, --encrypt`：加密模式（默认）
- `-d, --decrypt`：解密模式
- `-k, --key KEY`：指定加密/解密密钥
- `-i, --input FILE`：指定输入文件路径
- `-o, --output FILE`：指定输出文件路径

#### 使用示例

1. 加密文件
```bash
vigenere_cipher -e -k "SECRET" -i input.txt -o output.txt
```

2. 解密文件
```bash
vigenere_cipher -d -k "SECRET" -i encrypted.txt -o decrypted.txt
```

3. 直接在控制台显示结果
```bash
vigenere_cipher -e -k "SECRET" -i input.txt
```

### 交互式模式

如果未提供输入文件参数，程序将自动进入交互式模式：

```bash
vigenere_cipher
```

在交互式模式下：
1. 输入密钥
2. 选择操作模式（e=加密，d=解密）
3. 逐行输入文本进行处理
4. 输入"exit"退出交互式模式

## 重合指数说明

重合指数(IC)是衡量文本中字母分布均匀程度的指标，常用于密码分析：
- 英文文本的IC约为0.0667
- 随机文本的IC约为0.0385
- 维吉尼亚密码加密后的文本IC接近随机文本
- 正确解密后的文本IC应接近英文文本的IC值

## 代码规范

- 遵循现代C++编程规范
- 使用C++17标准
- 采用面向对象的设计思想
- 代码结构清晰，易于扩展
- 包含适当的错误处理

## 许可证

MIT License
