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
# IMPORTANT DEVELOPER NOTICE: Manual Stage Reconstruction Required

**Console Recomp Conversion Suite** works alongside **Console Auto-Toolkits** to automate executable scanning, texture/mesh ingestion, and **OpenGL 4.5 / DirectX 11 / DirectX 12** C++ render target scaffolding.

**Developers will have to rebuild game stages manually** after running the automated conversion pipeline, including:
- Level geometry placement and multi-mesh alignment
- 3x4 / 4x4 world transform verification and scale cleanup
- Collision bounds, triggers, and player/camera spawn points
- Lighting, fog, water/sky shaders, and atmosphere tuning
