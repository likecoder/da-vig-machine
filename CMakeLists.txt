cmake_minimum_required(VERSION 3.10)

# 项目名称和版本
project(VigenereCipher VERSION 1.0)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(vigenere_cipher
    src/main.cpp
    src/vigenere_cipher.cpp
    src/crypto_analyzer.cpp
    src/io_handler.cpp
)

# 包含头文件目录
target_include_directories(vigenere_cipher
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

# 安装目标
install(TARGETS vigenere_cipher
    RUNTIME DESTINATION bin
)
