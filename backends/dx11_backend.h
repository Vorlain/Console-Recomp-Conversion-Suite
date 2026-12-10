#pragma once
// Console Recomp Conversion Suite - DirectX 11 Render Backend
// Works alongside Console Auto-Toolkits.
// NOTE: Developers will have to rebuild game stages manually.
namespace recomp_suite {
struct Backend_DirectX_11 {
    static constexpr const char* kApiName = "DirectX 11";
    static constexpr const char* kDevNotice = "Developers will have to rebuild game stages manually.";
    void* device = nullptr;
    void* context = nullptr;
    void* swapChain = nullptr;
    void* rtv = nullptr;
    bool Init(void* nativeWindow, int width, int height);
    void BeginFrame(float r, float g, float b, float a);
    void EndFrame();
    void Shutdown();
};
} // namespace recomp_suite
