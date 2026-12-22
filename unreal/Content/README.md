# Content

Binary assets are authored in the editor and tracked with Git LFS.

- `Maps/L_Arena.umap` — create in editor (v0.1 proof of build)
- `Characters/` — import hunter.glb, soot.glb, bramble.glb, NPCs
- `Monsters/` — import tuskbane.glb first, then the remaining cast

Source GLBs live in the Three.js repo under `assets/models/` until cutover.
Import via Interchange; keep texture sizes capped (web download budget).
