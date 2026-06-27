#include "xinput_proxy.h"

#include "path_utils.h"

namespace
{
HMODULE g_real_xinput = nullptr;
std::filesystem::path g_real_xinput_path;

typedef struct _XINPUT_GAMEPAD
{
    WORD wButtons;
    BYTE bLeftTrigger;
    BYTE bRightTrigger;
    SHORT sThumbLX;
    SHORT sThumbLY;
    SHORT sThumbRX;
    SHORT sThumbRY;
} XINPUT_GAMEPAD, *PXINPUT_GAMEPAD;

typedef struct _XINPUT_STATE
{
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
} XINPUT_STATE, *PXINPUT_STATE;

typedef struct _XINPUT_VIBRATION
{
    WORD wLeftMotorSpeed;
    WORD wRightMotorSpeed;
} XINPUT_VIBRATION, *PXINPUT_VIBRATION;

typedef struct _XINPUT_CAPABILITIES
{
    BYTE Type;
    BYTE SubType;
    WORD Flags;
    XINPUT_GAMEPAD Gamepad;
    XINPUT_VIBRATION Vibration;
} XINPUT_CAPABILITIES, *PXINPUT_CAPABILITIES;

typedef struct _XINPUT_BATTERY_INFORMATION
{
    BYTE BatteryType;
    BYTE BatteryLevel;
} XINPUT_BATTERY_INFORMATION, *PXINPUT_BATTERY_INFORMATION;

typedef struct _XINPUT_KEYSTROKE
{
    WORD VirtualKey;
    WCHAR Unicode;
    WORD Flags;
    BYTE UserIndex;
    BYTE HidCode;
} XINPUT_KEYSTROKE, *PXINPUT_KEYSTROKE;

template <typename T>
T get_real_function(const char* name)
{
    if (!xinput_proxy::ensure_real_xinput_loaded())
        return nullptr;

    return reinterpret_cast<T>(GetProcAddress(g_real_xinput, name));
}
}

namespace xinput_proxy
{
bool ensure_real_xinput_loaded()
{
    if (g_real_xinput)
        return true;

    g_real_xinput_path = path_utils::get_system_xinput_path();
    g_real_xinput = LoadLibraryW(g_real_xinput_path.c_str());
    return g_real_xinput != nullptr;
}

std::filesystem::path real_xinput_path()
{
    if (g_real_xinput_path.empty())
        g_real_xinput_path = path_utils::get_system_xinput_path();

    return g_real_xinput_path;
}
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputGetState(DWORD dwUserIndex, XINPUT_STATE* pState)
{
    using Fn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
    static Fn fn = get_real_function<Fn>("XInputGetState");
    return fn ? fn(dwUserIndex, pState) : ERROR_DEVICE_NOT_CONNECTED;
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputSetState(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration)
{
    using Fn = DWORD(WINAPI*)(DWORD, XINPUT_VIBRATION*);
    static Fn fn = get_real_function<Fn>("XInputSetState");
    return fn ? fn(dwUserIndex, pVibration) : ERROR_DEVICE_NOT_CONNECTED;
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputGetCapabilities(DWORD dwUserIndex, DWORD dwFlags, XINPUT_CAPABILITIES* pCapabilities)
{
    using Fn = DWORD(WINAPI*)(DWORD, DWORD, XINPUT_CAPABILITIES*);
    static Fn fn = get_real_function<Fn>("XInputGetCapabilities");
    return fn ? fn(dwUserIndex, dwFlags, pCapabilities) : ERROR_DEVICE_NOT_CONNECTED;
}

extern "C" __declspec(dllexport)
void WINAPI XInputEnable(BOOL enable)
{
    using Fn = void(WINAPI*)(BOOL);
    static Fn fn = get_real_function<Fn>("XInputEnable");

    if (fn)
        fn(enable);
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputGetAudioDeviceIds(
    DWORD dwUserIndex,
    LPWSTR pRenderDeviceId,
    UINT* pRenderCount,
    LPWSTR pCaptureDeviceId,
    UINT* pCaptureCount)
{
    using Fn = DWORD(WINAPI*)(DWORD, LPWSTR, UINT*, LPWSTR, UINT*);
    static Fn fn = get_real_function<Fn>("XInputGetAudioDeviceIds");

    return fn
        ? fn(dwUserIndex, pRenderDeviceId, pRenderCount, pCaptureDeviceId, pCaptureCount)
        : ERROR_DEVICE_NOT_CONNECTED;
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputGetBatteryInformation(
    DWORD dwUserIndex,
    BYTE devType,
    XINPUT_BATTERY_INFORMATION* pBatteryInformation)
{
    using Fn = DWORD(WINAPI*)(DWORD, BYTE, XINPUT_BATTERY_INFORMATION*);
    static Fn fn = get_real_function<Fn>("XInputGetBatteryInformation");

    return fn ? fn(dwUserIndex, devType, pBatteryInformation) : ERROR_DEVICE_NOT_CONNECTED;
}

extern "C" __declspec(dllexport)
DWORD WINAPI XInputGetKeystroke(DWORD dwUserIndex, DWORD dwReserved, PXINPUT_KEYSTROKE pKeystroke)
{
    using Fn = DWORD(WINAPI*)(DWORD, DWORD, PXINPUT_KEYSTROKE);
    static Fn fn = get_real_function<Fn>("XInputGetKeystroke");
    return fn ? fn(dwUserIndex, dwReserved, pKeystroke) : ERROR_EMPTY;
}
