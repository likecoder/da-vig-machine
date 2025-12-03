#ifndef IO_HANDLER_H
#define IO_HANDLER_H

#include <string>
#include <optional>

class IOHandler {
public:
    static std::optional<std::string> readFile(const std::string& file_path);
    static bool writeFile(const std::string& file_path, const std::string& content);
    static void interactiveMode();
};

#endif // IO_HANDLER_H
