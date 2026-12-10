#pragma once
// Console Recomp Conversion Suite - DirectX 12 Render Backend
// Works alongside Console Auto-Toolkits.
// NOTE: Developers will have to rebuild game stages manually.
namespace recomp_suite {
struct Backend_DirectX_12 {
    static constexpr const char* kApiName = "DirectX 12";
    static constexpr const char* kDevNotice = "Developers will have to rebuild game stages manually.";
    void* device = nullptr;
    void* cmdQueue = nullptr;
    void* swapChain = nullptr;
    void* rtvHeap = nullptr;
    void* renderTargets[2] = { nullptr, nullptr };
    void* cmdAlloc = nullptr;
    void* cmdList = nullptr;
    unsigned int rtvDescSize = 0;
    unsigned int frameIndex = 0;
    bool Init(void* nativeWindow, int width, int height);
    void BeginFrame(float r, float g, float b, float a);
    void EndFrame();
    void Shutdown();
};
} // namespace recomp_suite
