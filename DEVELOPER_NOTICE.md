# IMPORTANT DEVELOPER NOTICE: Manual Stage Reconstruction Required

## Overview
**Console Recomp Conversion Suite** works alongside **Console Auto-Toolkits** to automate executable scanning, texture extraction, mesh conversion, and **OpenGL 4.5 / DirectX 11 / DirectX 12** C++ render target scaffolding.

## Developer Responsibility
**Developers will have to rebuild game stages manually** after running the automated conversion pipeline, including:
- Level geometry placement and multi-mesh alignment
- 3x4 / 4x4 world transform verification and scale cleanup
- Collision bounds, triggers, and player/camera spawn points
- Lighting, fog, water/sky shaders, and atmosphere tuning
