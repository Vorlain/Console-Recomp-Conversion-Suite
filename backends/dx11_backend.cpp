#include "dx11_backend.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#endif

namespace recomp_suite {

bool Backend_DirectX_11::Init(void* nativeWindow, int width, int height) {
#ifdef _WIN32
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2; sd.BufferDesc.Width = static_cast<UINT>(width); sd.BufferDesc.Height = static_cast<UINT>(height);
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = static_cast<HWND>(nativeWindow); sd.SampleDesc.Count = 1; sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr; IDXGISwapChain* sc = nullptr;
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &sd, &sc, &dev, nullptr, &ctx)))
        return false;

    ID3D11Texture2D* backBuf = nullptr; ID3D11RenderTargetView* targetView = nullptr;
    sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&backBuf));
    if (backBuf) { dev->CreateRenderTargetView(backBuf, nullptr, &targetView); backBuf->Release(); }
    D3D11_VIEWPORT vp = { 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, 1.0f };
    ctx->RSSetViewports(1, &vp);
    device = dev; context = ctx; swapChain = sc; rtv = targetView;
    return targetView != nullptr;
#else
    (void)nativeWindow; (void)width; (void)height; return false;
#endif
}

void Backend_DirectX_11::BeginFrame(float r, float g, float b, float a) {
#ifdef _WIN32
    if (!context || !rtv) return;
    auto* ctx = static_cast<ID3D11DeviceContext*>(context);
    auto* view = static_cast<ID3D11RenderTargetView*>(rtv);
    const float clearColor[4] = { r, g, b, a };
    ctx->OMSetRenderTargets(1, &view, nullptr);
    ctx->ClearRenderTargetView(view, clearColor);
#else
    (void)r; (void)g; (void)b; (void)a;
#endif
}

void Backend_DirectX_11::EndFrame() {
#ifdef _WIN32
    if (swapChain) static_cast<IDXGISwapChain*>(swapChain)->Present(1, 0);
#endif
}

void Backend_DirectX_11::Shutdown() {
#ifdef _WIN32
    if (rtv) { static_cast<ID3D11RenderTargetView*>(rtv)->Release(); rtv = nullptr; }
    if (swapChain) { static_cast<IDXGISwapChain*>(swapChain)->Release(); swapChain = nullptr; }
    if (context) { static_cast<ID3D11DeviceContext*>(context)->Release(); context = nullptr; }
    if (device) { static_cast<ID3D11Device*>(device)->Release(); device = nullptr; }
#endif
}

} // namespace recomp_suite
