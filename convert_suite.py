# Console Recomp Conversion Suite

Universal multi-console to PC graphics & asset conversion suite supporting **OpenGL 4.5**, **DirectX 11**, and **DirectX 12** with C++20 render backends.

## Supported Consoles

| Console | Executable Signatures | Native Texture / Mesh Formats |
| :--- | :--- | :--- |
| **PSX (PlayStation 1)** | SLUS_, SCUS_, SLES_, .EXE | .TIM, .TMD, .RSD |
| **PS2 (PlayStation 2)** | SLUS_, SCUS_, SLES_, .ELF | .TM2, .GDM, .DFF |
| **PS3 (PlayStation 3)** | EBOOT.BIN, PARAM.SFO | .GTF, .DDS, .EDGE |
| **PSP (PlayStation Portable)** | EBOOT.PBP, BOOT.BIN | .GIM, .GMO |
| **Original Xbox** | default.xbe, .XBE | .XPR, .DDS, .XBG |
| **Xbox 360** | default.xex, .XEX | .XPR2, .DDS, .XMA |
| **GameCube / Wii** | oot.dol, .DOL, .REL | .TPL, .BMD, .BDL |

## Ecosystem Integration
- **Console Auto-Toolkits**: Handle binary lifting, bytecode translation, and automated asset extraction.
- **Console Recomp Conversion Suite**: Provides the unified C++20 **OpenGL 4.5 / DirectX 11 / DirectX 12** render backends (ackends/), CMake build library (ecomp_pc_backends), and stage manifest generators (convert_suite.py) that work directly alongside Console Auto-Toolkits.

> **IMPORTANT DEVELOPER NOTICE:**
> Automated conversion kits handle executable/asset ingestion and graphics API scaffolding only. **Developers will have to rebuild game stages manually** (including level geometry placement, transform alignment, collision bounds, lighting, and camera spawns).

## Quick Start
`ash
python convert_suite.py --input <extracted_game_dir> --output <out_project_dir> --console auto --backend all
`
"@ | Set-Content -Encoding UTF8 "README.md"

@"
import argparse, json, os, shutil

BANNER = '''
================================================================================
  CONSOLE RECOMP CONVERSION SUITE  |  PSX / PS2 / PS3 / PSP / XBOX / X360 / WII
  Target Graphics APIs: OpenGL 4.5  |  DirectX 11  |  DirectX 12
--------------------------------------------------------------------------------
  Works alongside Console Auto-Toolkits to scaffold native PC render targets.
  NOTE: Developers will have to rebuild game stages manually after conversion.
================================================================================
'''

PROFILES = {
    "psx":     {"name": "PlayStation (PSX)",    "execs": [".exe"],         "prefixes": ["slus_", "scus_", "sles_"], "tex": [".tim", ".bmp"],        "mesh": [".tmd", ".rsd", ".obj"]},
    "ps2":     {"name": "PlayStation 2 (PS2)",  "execs": [".elf"],         "prefixes": ["slus_", "scus_", "sles_"], "tex": [".tm2", ".png", ".dds"], "mesh": [".gdm", ".dff", ".obj"]},
    "ps3":     {"name": "PlayStation 3 (PS3)",  "execs": [".bin", ".self"],"prefixes": ["eboot"],                   "tex": [".gtf", ".dds", ".png"], "mesh": [".edge", ".dae", ".obj"]},
    "psp":     {"name": "PlayStation Portable", "execs": [".pbp", ".prx"], "prefixes": ["eboot", "boot"],           "tex": [".gim", ".tm2", ".png"], "mesh": [".gmo", ".obj"]},
    "xbox":    {"name": "Original Xbox",        "execs": [".xbe"],         "prefixes": ["default"],                 "tex": [".xpr", ".dds", ".tga"], "mesh": [".xbg", ".x", ".obj"]},
    "xbox360": {"name": "Xbox 360",             "execs": [".xex"],         "prefixes": ["default"],                 "tex": [".xpr2", ".dds"],        "mesh": [".xma", ".obj"]},
    "gcn_wii": {"name": "GameCube / Wii",       "execs": [".dol", ".rel"], "prefixes": ["boot", "main"],            "tex": [".tpl", ".png"],         "mesh": [".bmd", ".bdl", ".obj"]},
}

def detect_console(src_dir):
    lows = [f.lower() for _, _, files in os.walk(src_dir) for f in files]
    if any(f.endswith(".xex") for f in lows): return "xbox360"
    if any(f.endswith(".xbe") for f in lows): return "xbox"
    if any(f == "param.sfo" or f.endswith(".gtf") for f in lows): return "ps3"
    if any(f.endswith((".pbp", ".gim", ".gmo")) for f in lows): return "psp"
    if any(f.endswith((".dol", ".tpl", ".bmd")) for f in lows): return "gcn_wii"
    if any(f.endswith((".tm2", ".gdm", ".elf")) for f in lows): return "ps2"
    if any(f.endswith((".tim", ".tmd")) for f in lows): return "psx"
    return "ps2"

def main():
    print(BANNER)
    ap = argparse.ArgumentParser()
    ap.add_argument("--input", required=True)
    ap.add_argument("--output", required=True)
    ap.add_argument("--console", default="auto", choices=["auto"] + sorted(PROFILES.keys()))
    ap.add_argument("--backend", default="all", choices=["opengl", "dx11", "dx12", "all"])
    args = ap.parse_args()

    cid = detect_console(args.input) if args.console == "auto" else args.console
    prof = PROFILES[cid]
    os.makedirs(args.output, exist_ok=True)
    shutil.copytree(os.path.join(os.path.dirname(os.path.abspath(__file__)), "backends"), os.path.join(args.output, "backends"), dirs_exist_ok=True)

    manifest = {
        "console_id": cid, "console_name": prof["name"], "target_backend": args.backend,
        "ecosystem_note": "Works alongside Console Auto-Toolkits.",
        "developer_notice": "Developers will have to rebuild game stages manually.", "stages": []
    }
    json.dump(manifest, open(os.path.join(args.output, "stage_manifest.json"), "w", encoding="utf-8"), indent=2)
    print(f"[OK] Console: {prof['name']} | Backend: {args.backend.upper()} | Output: {args.output}")
    print("[REMINDER] Developers will have to rebuild game stages manually.")

if __name__ == "__main__":
    main()
