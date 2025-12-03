# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(VigenereCipherMachine)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 可执行文件名称
set(EXECUTABLE_NAME "vigenere_cipher")
set(TEST_EXECUTABLE_NAME "test_vigenere_cipher")

# 源文件
set(SOURCE_FILES vigenere_cipher.cpp)
set(TEST_SOURCE_FILES test_cipher.cpp)

# 创建主程序可执行文件
add_executable(${EXECUTABLE_NAME} ${SOURCE_FILES})

# 创建测试程序可执行文件
add_executable(${TEST_EXECUTABLE_NAME} ${TEST_SOURCE_FILES})

# 设置编译选项
if(MSVC)
    # MSVC 编译器选项
    target_compile_options(${EXECUTABLE_NAME} PRIVATE /EHsc /W4)
    target_compile_options(${TEST_EXECUTABLE_NAME} PRIVATE /EHsc /W4)
else()
    # GCC/Clang 编译器选项
    target_compile_options(${EXECUTABLE_NAME} PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(${TEST_EXECUTABLE_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# 安装目标
install(TARGETS ${EXECUTABLE_NAME} DESTINATION bin)

# 测试目标
enable_testing()
add_test(NAME AllTests COMMAND ${TEST_EXECUTABLE_NAME})