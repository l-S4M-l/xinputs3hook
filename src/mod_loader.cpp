#include "mod_loader.h"

#include "logger.h"
#include "path_utils.h"
#include "xinput_proxy.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

namespace
{
std::vector<HMODULE> g_loaded_mods;

std::wstring quote_path(const std::filesystem::path& path)
{
    return L"\"" + path.wstring() + L"\"";
}

std::wstring widen(const std::string& text)
{
    return std::wstring(text.begin(), text.end());
}

bool is_path_inside_folder(const std::filesystem::path& path, const std::filesystem::path& folder)
{
    std::error_code ec;
    const std::filesystem::path normalized_path = std::filesystem::weakly_canonical(path, ec);
    if (ec)
        return false;

    const std::filesystem::path normalized_folder = std::filesystem::weakly_canonical(folder, ec);
    if (ec)
        return false;

    auto path_it = normalized_path.begin();
    auto folder_it = normalized_folder.begin();

    for (; folder_it != normalized_folder.end(); ++folder_it, ++path_it)
    {
        if (path_it == normalized_path.end())
            return false;

        if (_wcsicmp(path_it->c_str(), folder_it->c_str()) != 0)
            return false;
    }

    return true;
}

std::vector<std::filesystem::path> find_mod_dlls(const std::filesystem::path& mods_folder, Logger& logger)
{
    std::vector<std::filesystem::path> dlls;

    std::error_code ec;
    if (!std::filesystem::exists(mods_folder, ec))
    {
        logger.log(L"Mods folder does not exist after create attempt: " + quote_path(mods_folder));
        return dlls;
    }

    std::filesystem::recursive_directory_iterator it(
        mods_folder,
        std::filesystem::directory_options::skip_permission_denied,
        ec);

    if (ec)
    {
        logger.log(L"Failed to start Mods folder scan: " + widen(ec.message()));
        return dlls;
    }

    const std::filesystem::recursive_directory_iterator end;
    for (; it != end; it.increment(ec))
    {
        if (ec)
        {
            logger.log(L"Directory scan error: " + widen(ec.message()));
            ec.clear();
            continue;
        }

        if (it.depth() >= 5 && it->is_directory(ec))
            it.disable_recursion_pending();

        if (!it->is_regular_file(ec))
            continue;

        if (_wcsicmp(it->path().extension().c_str(), L".dll") != 0)
            continue;

        if (!is_path_inside_folder(it->path(), mods_folder))
        {
            logger.log(L"Skipping DLL outside Mods folder after path normalization: " + quote_path(it->path()));
            continue;
        }

        dlls.push_back(it->path());
    }

    std::sort(dlls.begin(), dlls.end(), [](const auto& left, const auto& right) {
        return _wcsicmp(left.wstring().c_str(), right.wstring().c_str()) < 0;
    });

    return dlls;
}

void load_mods(const std::vector<std::filesystem::path>& dlls, Logger& logger)
{
    if (dlls.empty())
    {
        logger.log(L"No mod DLLs found.");
        return;
    }

    for (const auto& dll_path : dlls)
    {
        logger.log(L"Loading mod DLL: " + quote_path(dll_path));

        SetLastError(ERROR_SUCCESS);
        HMODULE mod = LoadLibraryW(dll_path.c_str());
        if (!mod)
        {
            const DWORD error = GetLastError();
            logger.log_error(L"LoadLibraryW " + quote_path(dll_path), error);
            continue;
        }

        g_loaded_mods.push_back(mod);

        std::wstringstream line;
        line << L"Loaded mod DLL successfully: " << quote_path(dll_path)
             << L" handle=0x" << std::hex << reinterpret_cast<std::uintptr_t>(mod);
        logger.log(line.str());
    }
}

DWORD WINAPI modloader_worker(LPVOID parameter)
{
    HMODULE proxy_module = reinterpret_cast<HMODULE>(parameter);

    const std::filesystem::path proxy_path = path_utils::get_module_path(proxy_module);
    const std::filesystem::path host_exe_path = path_utils::get_host_exe_path();
    const std::filesystem::path game_folder = path_utils::get_parent_folder(host_exe_path);
    const std::filesystem::path mods_folder = game_folder / L"Mods";
    const std::filesystem::path log_path = game_folder / L"modloader.log";

    Logger logger;
    logger.open(log_path);

    logger.log(L"========================================");
    logger.log(L"Modloader startup");
    logger.log(L"Proxy DLL path: " + quote_path(proxy_path));
    logger.log(L"Host exe path: " + quote_path(host_exe_path));
    logger.log(L"Game folder path: " + quote_path(game_folder));
    logger.log(L"Mods folder path: " + quote_path(mods_folder));
    logger.log(L"Real System32 XInput path: " + quote_path(xinput_proxy::real_xinput_path()));

    std::error_code ec;
    std::filesystem::create_directories(mods_folder, ec);
    if (ec)
        logger.log(L"Failed to create Mods folder: " + widen(ec.message()));
    else
        logger.log(L"Mods folder is ready.");

    load_mods(find_mod_dlls(mods_folder, logger), logger);
    logger.log(L"Modloader worker finished startup work.");

    return 0;
}
}

void start_modloader_thread(HMODULE proxy_module)
{
    HANDLE thread = CreateThread(nullptr, 0, modloader_worker, proxy_module, 0, nullptr);
    if (thread)
        CloseHandle(thread);
}
