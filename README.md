# XInput DLL Proxy Modloader

This project builds a Windows x64 `XInput1_4.dll` proxy for a local Skate 3 modding setup.

The proxy forwards normal XInput calls to the real Windows DLL at `C:\Windows\System32\XInput1_4.dll`, starts a small worker thread, creates a `Mods` folder beside the host game `.exe`, and loads `.dll` files from that folder. It also builds a tiny `example_mod.dll` for testing.

This stage does not use injection, hooks, memory patching, networking, anti-cheat bypassing, or online cheating features.

## Requirements

- Windows
- CMake on PATH
- Visual Studio 2022 Build Tools with the "Desktop development with C++" workload

## Build

Run this from a normal Command Prompt or VS Code terminal:

```bat
build.bat
```

The build outputs are:

```text
dist\XInput1_4.dll
dist\example_mod.dll
```

## First Install

1. Run `build.bat`.
2. Copy `dist\XInput1_4.dll` beside the game `.exe`.

The folder should look like:

```text
GameFolder\
  game.exe
  XInput1_4.dll
```

## First Run

Launch the game once. If the proxy loads, it should create:

```text
GameFolder\Mods\
GameFolder\modloader.log
```

Open `modloader.log` and confirm it contains the proxy DLL path, host exe path, game folder path, Mods folder path, and real System32 XInput path.

## Example Mod Test

1. Copy `dist\example_mod.dll` into `GameFolder\Mods`.
2. Run the game again.
3. Confirm `GameFolder\modloader.log` says `example_mod.dll` loaded successfully.
4. Confirm this file exists:

```text
GameFolder\example_mod_success.txt
```

## Runtime Layout

```text
GameFolder\
  game.exe
  XInput1_4.dll
  modloader.log
  Mods\
    example_mod.dll
```

Nested mod folders are supported up to 5 levels deep, for example:

```text
Mods\camera\camera_mod.dll
Mods\memory\memory_bridge.dll
Mods\test\example_mod.dll
```

Mods do not need to export a special function. The loader simply calls `LoadLibraryW`, so older DLL mods that initialize from their own `DllMain` can work.

## Troubleshooting

### No log created

The local `XInput1_4.dll` probably did not load. Make sure it is copied directly beside the actual game `.exe`, not inside `Mods`.

### Local XInput1_4.dll not loading

Some programs may not import `XInput1_4.dll`, or may load another XInput version. Use Process Explorer, select the game process, open the DLL/module view, and check whether the loaded `XInput1_4.dll` path points to the game folder.

### Game crashes on launch

Temporarily move all DLLs out of `Mods` and try again. If the game starts, one of the mod DLLs likely crashes during its own load.

### A mod DLL fails to load

Check `modloader.log`. Failed loads include the full path, `GetLastError()` code, and a readable Windows error message.

### Missing dependencies in a mod DLL

If Windows reports that a module could not be found, the mod DLL itself may exist but one of its dependencies may be missing. Put required dependency DLLs beside the game `.exe` or in a normal Windows DLL search location.

### Checking the loaded DLL path in Process Explorer

Use Microsoft Process Explorer, select the running game, and inspect the lower DLL pane. The proxy should show as loaded from the game folder, while the real XInput dependency loaded by the proxy should come from `C:\Windows\System32\XInput1_4.dll`.
