#include "logger.h"

#include "path_utils.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <chrono>
#include <iomanip>
#include <sstream>

bool Logger::open(const std::filesystem::path& log_path)
{
    std::lock_guard<std::mutex> lock(mutex_);
    stream_.open(log_path, std::ios::app);

    if (!stream_.is_open())
        OutputDebugStringW((L"[modloader] Failed to open log file: " + log_path.wstring() + L"\n").c_str());

    return stream_.is_open();
}

void Logger::log(const std::wstring& message)
{
    std::lock_guard<std::mutex> lock(mutex_);

    const std::wstring line = L"[" + timestamp() + L"] " + message;

    if (!stream_.is_open())
    {
        OutputDebugStringW((L"[modloader] " + line + L"\n").c_str());
        return;
    }

    stream_ << line << std::endl;
}

void Logger::log_error(const std::wstring& action, unsigned long error_code)
{
    std::wstringstream line;
    line << action << L" failed. GetLastError=" << error_code
         << L" (" << path_utils::format_windows_error(error_code) << L")";
    log(line.str());
}

std::wstring Logger::timestamp()
{
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm local_time{};
    localtime_s(&local_time, &time);

    std::wstringstream stream;
    stream << std::put_time(&local_time, L"%Y-%m-%d %H:%M:%S");
    return stream.str();
}
