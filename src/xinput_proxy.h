#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <filesystem>

namespace xinput_proxy
{
bool ensure_real_xinput_loaded();
std::filesystem::path real_xinput_path();
}
