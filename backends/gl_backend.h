#pragma once
// Console Recomp Conversion Suite - OpenGL 4.5 Render Backend
// Works alongside Console Auto-Toolkits.
// NOTE: Developers will have to rebuild game stages manually.
namespace recomp_suite {
struct Backend_OpenGL_4_5 {
    static constexpr const char* kApiName = "OpenGL 4.5";
    static constexpr const char* kDevNotice = "Developers will have to rebuild game stages manually.";
    void* hwnd = nullptr;
    void* hdc = nullptr;
    void* hglrc = nullptr;
    bool Init(void* nativeWindow, int width, int height);
    void BeginFrame(float r, float g, float b, float a);
    void EndFrame();
    void Shutdown();
};
} // namespace recomp_suite
