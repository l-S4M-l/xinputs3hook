#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "mod_loader.h"
#include "xinput_proxy.h"


BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);

        xinput_proxy::ensure_real_xinput_loaded();

#ifdef MODLOADER_SHOW_MESSAGEBOX
        MessageBoxW(nullptr, L"XInput1_4.dll proxy loaded.", L"Modloader", MB_OK | MB_ICONINFORMATION);
#endif

        start_modloader_thread(hModule);
    }

    return TRUE;
}
