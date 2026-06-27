#pragma once

#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

class Logger
{
public:
    bool open(const std::filesystem::path& log_path);
    void log(const std::wstring& message);
    void log_error(const std::wstring& action, unsigned long error_code);

private:
    static std::wstring timestamp();

    std::mutex mutex_;
    std::wofstream stream_;
};
