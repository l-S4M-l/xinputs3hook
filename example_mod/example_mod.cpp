#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace
{
HMODULE g_module = nullptr;

std::filesystem::path get_module_path(HMODULE module)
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

std::wstring timestamp()
{
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm local_time{};
    localtime_s(&local_time, &time);

    std::wstringstream stream;
    stream << std::put_time(&local_time, L"%Y-%m-%d %H:%M:%S");
    return stream.str();
}

DWORD WINAPI worker_thread(LPVOID)
{
    const std::filesystem::path host_exe_path = get_module_path(nullptr);
    const std::filesystem::path dll_path = get_module_path(g_module);
    const std::filesystem::path output_path = host_exe_path.parent_path() / L"example_mod_success.txt";

    std::wofstream output(output_path, std::ios::trunc);
    if (output.is_open())
    {
        output << L"example_mod.dll loaded successfully." << std::endl;
        output << L"Timestamp: " << timestamp() << std::endl;
        output << L"Example mod DLL path: " << dll_path.wstring() << std::endl;
        output << L"Host exe path: " << host_exe_path.wstring() << std::endl;
    }

    return 0;
}
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        g_module = hModule;
        DisableThreadLibraryCalls(hModule);

        HANDLE thread = CreateThread(nullptr, 0, worker_thread, nullptr, 0, nullptr);
        if (thread)
            CloseHandle(thread);
    }

    return TRUE;
}
