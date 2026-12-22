# Setup on Thio's laptop (Windows host for Wasm packaging)

1. Install Unreal Engine **5.9** (Epic Games Launcher). If the Wasm
   platform is missing from the Launcher build, Epic's release notes say a
   source build is required — stop and report back before starting one;
   it is a multi-hour, ~hundreds-of-GB commitment on 16 GB RAM.
2. Install Visual Studio with the **Desktop development with C++** workload.
3. Emscripten SDK **6.0.10 exactly**:
   ```
   git clone https://github.com/emscripten-core/emsdk.git
   cd emsdk
   emsdk install 6.0.10
   emsdk activate 6.0.10 --permanent
   ```
   Set `WASM_EMSDK_ROOT` to the emsdk folder. Do not install `latest`.
4. Open `MHW.uproject`, let it build the MHW module.
5. In editor: create `Content/Maps/L_Arena` (Basic level), set it as
   Editor Startup Map + Game Default Map, place a PlayerStart, set
   GameMode to `AHuntGameMode` (already the global default in config).
6. Check `Platforms > SDK Management > Wasm` reads 6.0.10 / 6.0.10.
7. Package: `Platforms > Package Project`, Package For **Wasm**,
   configuration **Shipping** (deploy tools refuse Development).
8. Serve the staged `Wasm/` folder with the generated `serve.py`/Play
   script — double-clicking index.html will not work (isolation headers).
9. Test in Chrome, then iPhone Safari. Send Muse: download size, load
   time, FPS, screenshots, and any console `UE_RUN ERROR` text.

CLI packaging equivalent:
```
Engine\Build\BatchFiles\RunUAT.bat BuildCookRun -project=<path>\MHW.uproject -platform=Wasm -clientconfig=Shipping -build -cook -stage -pak -iostore -package -archive -archivedirectory=<out> -unattended
```
