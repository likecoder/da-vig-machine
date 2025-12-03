# 编译器
CXX = g++

# 编译选项
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2

# 目标文件
TARGET = vigenere_cipher

# 源文件
SRCS = main.cpp vigenere_cipher.cpp io_handler.cpp

# 头文件
HDRS = vigenere_cipher.h io_handler.h

# 目标文件列表
OBJS = $(SRCS:.cpp=.o)

# 默认目标
all: $(TARGET)

# 链接目标文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译源文件为目标文件
%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

# 安装程序
install:
	cp $(TARGET) /usr/local/bin/

# 卸载程序
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# 声明伪目标
.PHONY: all clean install uninstall
