#include "path_utils.h"

#include <vector>

namespace
{
std::filesystem::path get_module_filename(HMODULE module)
{
    std::vector<wchar_t> buffer(MAX_PATH);

    for (;;)
    {
        const DWORD length = GetModuleFileNameW(module, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0)
            return {};

        if (length < buffer.size() - 1)
            return std::filesystem::path(std::wstring(buffer.data(), length));

        buffer.resize(buffer.size() * 2);
    }
}
}

namespace path_utils
{
std::filesystem::path get_module_path(HMODULE module)
{
    return get_module_filename(module);
}

std::filesystem::path get_host_exe_path()
{
    return get_module_filename(nullptr);
}

std::filesystem::path get_parent_folder(const std::filesystem::path& path)
{
    return path.parent_path();
}

std::filesystem::path get_system_xinput_path()
{
    std::vector<wchar_t> buffer(MAX_PATH);
    const UINT length = GetSystemDirectoryW(buffer.data(), static_cast<UINT>(buffer.size()));

    if (length > 0 && length < buffer.size())
        return std::filesystem::path(std::wstring(buffer.data(), length)) / L"XInput1_4.dll";

    return std::filesystem::path(L"C:\\Windows\\System32\\XInput1_4.dll");
}

std::wstring format_windows_error(DWORD error_code)
{
    wchar_t* message = nullptr;
    const DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER |
                        FORMAT_MESSAGE_FROM_SYSTEM |
                        FORMAT_MESSAGE_IGNORE_INSERTS;

    const DWORD length = FormatMessageW(
        flags,
        nullptr,
        error_code,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        reinterpret_cast<LPWSTR>(&message),
        0,
        nullptr);

    if (length == 0 || !message)
        return L"Unknown error";

    std::wstring result(message, length);
    LocalFree(message);

    while (!result.empty() && (result.back() == L'\r' || result.back() == L'\n' || result.back() == L' '))
        result.pop_back();

    return result;
}
}
