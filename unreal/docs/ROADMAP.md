# MHW — Unreal Engine 5.9 Web Roadmap

Decision (2026-12-23, Thio): rebuild MHW in Unreal Engine 5.9 and ship the
experimental Wasm/WebGPU web build, replacing the Three.js version.
The Three.js build stays live at https://mhw.ath1t.workers.dev/ until the
UE web build is proven loading and playable — replacement is a cutover,
not a deletion first.

## Hard constraints (checked 2026-12-23)

- UE 5.9 web target is experimental: WebAssembly + WebGPU, mobile renderer.
  No Nanite, Virtual Shadow Maps, or hardware ray tracing in browser.
- C++ project required. Emscripten SDK **6.0.10 exactly** (other versions rejected).
- Packaging documented from a Windows host (Visual Studio C++ workload).
  Whether the Launcher build suffices or a source engine build is required
  is contradicted between Epic's tutorial and release announcement — verify
  on first install before committing days to a source build.
- Chrome is Epic's reference browser. iPhone Safari WebGPU behaviour is a
  device check, not an assumption.
- Hosting must send cross-origin isolation headers (see WEB_HOSTING.md),
  answer byte ranges, and not gzip on the fly (stage already ships .br).
- First-load download will be far larger than the ~10 MB Three.js build
  (MegaJam web builds measured up to ~353 MB). Budget assets accordingly;
  Myanmar mobile data is a design constraint, not an afterthought.
- Dev machine: Acer Nitro, RTX 4050, 16 GB RAM — below Epic's recommended
  32 GB / 8 GB VRAM. Keep scenes light, texture sizes capped, shader
  compiles patient. Muse's VM has no GPU: Muse writes code/project files,
  Thio runs the editor and packaging, screenshots/logs come back here.

## Versions (one reviewable PR each)

### v0.1 — Proof of build (the gate for everything else)
- [ ] UE 5.9 + Emscripten 6.0.10 installed on Thio's machine
- [ ] This scaffold opens, compiles, empty arena map created in editor
- [ ] Hunter capsule + spring-arm camera + WASD/mouse move in PIE
- [ ] Shipping Wasm package produced and served locally with COOP/COEP
- [ ] Loads in Chrome on Thio's laptop; record download size + load time
- [ ] Loads (or honestly fails) on Thio's iPhone Safari; record result
Exit criteria: a playable link-equivalent locally. If this fails, stop and
re-decide before porting content.

### v0.2 — One hunt, greybox
- Tuskbane imported from existing Blender GLB, idle/attack anims wired
- Hunter attack/dodge/stamina/health, monster HP, part-break thresholds,
  enrage, flee-to-nest, carve — rules ported from js/logic.js behaviour
- HUD: health/stamina, timer, 3-faint limit
- Touch: virtual stick + attack/dodge buttons (landscape)

### v0.3 — Shadebloom Hamlet
- Village hub: Quest Board, Steam Kitchen, Ember Forge, Trail Pack
- 4 quest scrolls with unlock order, meals, forging, kit chest
- SaveGame slot; one-time import of `mhw-save-v2` fields where mappable

### v0.4 — Full cast and weapons
- Remaining monsters, Soot + Bramble companions, Threadling silkbind,
  monster riding, Long Blade / Great Cleaver / Twin Fangs movesets
- Capture (snare + drowsy vials), scout lumenmoths, camp tent

### v0.5 — Cutover
- Cloudflare Worker serves UE build with isolation headers (WEB_HOSTING.md)
- Verify live in Chrome + iPhone, download size and FPS recorded
- README/profile updated; Three.js build archived in repo history/branch
- PR #7 (NVIDIA smoke) closed or carried over deliberately, not by accident

## Asset reuse
Existing Blender GLBs (hunter, 4 monsters, Soot, Bramble, NPCs) import via
Interchange. UI portraits/icons reuse as UMG textures. Nothing copyrighted;
all names/art remain original.
