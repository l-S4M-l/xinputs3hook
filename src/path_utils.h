#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <filesystem>
#include <string>

namespace path_utils
{
std::filesystem::path get_module_path(HMODULE module);
std::filesystem::path get_host_exe_path();
std::filesystem::path get_parent_folder(const std::filesystem::path& path);
std::filesystem::path get_system_xinput_path();
std::wstring format_windows_error(DWORD error_code);
}
