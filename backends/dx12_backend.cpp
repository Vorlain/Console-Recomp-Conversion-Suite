#include "dx12_backend.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#endif

namespace recomp_suite {

bool Backend_DirectX_12::Init(void* nativeWindow, int width, int height) {
#ifdef _WIN32
    IDXGIFactory4* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory4), reinterpret_cast<void**>(&factory)))) return false;

    ID3D12Device* dev = nullptr;
    if (FAILED(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), reinterpret_cast<void**>(&dev)))) {
        factory->Release(); return false;
    }

    D3D12_COMMAND_QUEUE_DESC qd = { D3D12_COMMAND_LIST_TYPE_DIRECT };
    ID3D12CommandQueue* queue = nullptr;
    if (FAILED(dev->CreateCommandQueue(&qd, __uuidof(ID3D12CommandQueue), reinterpret_cast<void**>(&queue)))) {
        dev->Release(); factory->Release(); return false;
    }

    DXGI_SWAP_CHAIN_DESC1 scd = {};
    scd.BufferCount = 2; scd.Width = static_cast<UINT>(width); scd.Height = static_cast<UINT>(height);
    scd.Format = DXGI_FORMAT_R8G8B8A8_UNORM; scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD; scd.SampleDesc.Count = 1;

    IDXGISwapChain1* sc1 = nullptr;
    if (FAILED(factory->CreateSwapChainForHwnd(queue, static_cast<HWND>(nativeWindow), &scd, nullptr, nullptr, &sc1))) {
        queue->Release(); dev->Release(); factory->Release(); return false;
    }
    IDXGISwapChain3* sc3 = nullptr;
    sc1->QueryInterface(__uuidof(IDXGISwapChain3), reinterpret_cast<void**>(&sc3));
    sc1->Release(); factory->Release();

    D3D12_DESCRIPTOR_HEAP_DESC hd = { D3D12_DESCRIPTOR_HEAP_TYPE_RTV, 2 };
    ID3D12DescriptorHeap* heap = nullptr;
    dev->CreateDescriptorHeap(&hd, __uuidof(ID3D12DescriptorHeap), reinterpret_cast<void**>(&heap));
    rtvDescSize = dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

    D3D12_CPU_DESCRIPTOR_HANDLE handle = heap->GetCPUDescriptorHandleForHeapStart();
    for (UINT n = 0; n < 2; ++n) {
        ID3D12Resource* rt = nullptr;
        sc3->GetBuffer(n, __uuidof(ID3D12Resource), reinterpret_cast<void**>(&rt));
        dev->CreateRenderTargetView(rt, nullptr, handle);
        renderTargets[n] = rt;
        handle.ptr += rtvDescSize;
    }

    ID3D12CommandAllocator* alloc = nullptr;
    ID3D12GraphicsCommandList* list = nullptr;
    dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, __uuidof(ID3D12CommandAllocator), reinterpret_cast<void**>(&alloc));
    dev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, alloc, nullptr, __uuidof(ID3D12GraphicsCommandList), reinterpret_cast<void**>(&list));
    list->Close();

    device = dev; cmdQueue = queue; swapChain = sc3; rtvHeap = heap; cmdAlloc = alloc; cmdList = list;
    frameIndex = sc3->GetCurrentBackBufferIndex();
    return true;
#else
    (void)nativeWindow; (void)width; (void)height; return false;
#endif
}

void Backend_DirectX_12::BeginFrame(float r, float g, float b, float a) {
#ifdef _WIN32
    if (!cmdAlloc || !cmdList || !rtvHeap || !swapChain) return;
    auto* alloc = static_cast<ID3D12CommandAllocator*>(cmdAlloc);
    auto* list = static_cast<ID3D12GraphicsCommandList*>(cmdList);
    auto* heap = static_cast<ID3D12DescriptorHeap*>(rtvHeap);
    auto* sc3 = static_cast<IDXGISwapChain3*>(swapChain);
    frameIndex = sc3->GetCurrentBackBufferIndex();

    alloc->Reset(); list->Reset(alloc, nullptr);
    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = static_cast<ID3D12Resource*>(renderTargets[frameIndex]);
    barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
    barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    list->ResourceBarrier(1, &barrier);

    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = heap->GetCPUDescriptorHandleForHeapStart();
    rtvHandle.ptr += static_cast<SIZE_T>(frameIndex) * rtvDescSize;
    const float clearColor[4] = { r, g, b, a };
    list->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);
#else
    (void)r; (void)g; (void)b; (void)a;
#endif
}

void Backend_DirectX_12::EndFrame() {
#ifdef _WIN32
    if (!cmdList || !cmdQueue || !swapChain) return;
    auto* list = static_cast<ID3D12GraphicsCommandList*>(cmdList);
    auto* queue = static_cast<ID3D12CommandQueue*>(cmdQueue);
    auto* sc3 = static_cast<IDXGISwapChain3*>(swapChain);

    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = static_cast<ID3D12Resource*>(renderTargets[frameIndex]);
    barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    list->ResourceBarrier(1, &barrier);
    list->Close();

    ID3D12CommandList* lists[] = { list };
    queue->ExecuteCommandLists(1, lists);
    sc3->Present(1, 0);
#endif
}

void Backend_DirectX_12::Shutdown() {
#ifdef _WIN32
    if (cmdList) { static_cast<ID3D12GraphicsCommandList*>(cmdList)->Release(); cmdList = nullptr; }
    if (cmdAlloc) { static_cast<ID3D12CommandAllocator*>(cmdAlloc)->Release(); cmdAlloc = nullptr; }
    for (int n = 0; n < 2; ++n) { if (renderTargets[n]) { static_cast<ID3D12Resource*>(renderTargets[n])->Release(); renderTargets[n] = nullptr; } }
    if (rtvHeap) { static_cast<ID3D12DescriptorHeap*>(rtvHeap)->Release(); rtvHeap = nullptr; }
    if (swapChain) { static_cast<IDXGISwapChain3*>(swapChain)->Release(); swapChain = nullptr; }
    if (cmdQueue) { static_cast<ID3D12CommandQueue*>(cmdQueue)->Release(); cmdQueue = nullptr; }
    if (device) { static_cast<ID3D12Device*>(device)->Release(); device = nullptr; }
#endif
}

} // namespace recomp_suite
