#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl/client.h>

#include <cstdint>
#include <memory>

#include "InputDevice.h"
#include "Window.h"
#include "Timer.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

struct Vertex
{
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT3 Normal;
};

struct alignas(256) ConstantBufferData
{
    DirectX::XMFLOAT4X4 World;
    DirectX::XMFLOAT4X4 View;
    DirectX::XMFLOAT4X4 Projection;
    DirectX::XMFLOAT4 LightDir;
    DirectX::XMFLOAT4 LightColor;
    DirectX::XMFLOAT4 CameraPos;
    DirectX::XMFLOAT4 ObjectColor;
};

class Framework
{
public:
    Framework(HINSTANCE hInstance, int width, int height);
    ~Framework();

    bool Initialize();
    int Run();

private:
    bool InitD3D12();
    bool InitDepthBuffer();
    bool InitRootSignature();
    bool InitPipelineState();
    bool InitCubeGeometry();
    bool InitConstantBuffer();

    void Update(float dt);
    void Render();
    void WaitForGpu();

    static constexpr UINT FrameCount = 2;

    HINSTANCE m_hInstance = nullptr;
    int m_width = 800;
    int m_height = 600;

    InputDevice m_input;
    std::unique_ptr<Window> m_window;
    Timer m_timer;

    // D3D12 core objects
    Microsoft::WRL::ComPtr<ID3D12Device> m_device;
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;
    Microsoft::WRL::ComPtr<IDXGISwapChain3> m_swapChain;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
    Microsoft::WRL::ComPtr<ID3D12Resource> m_renderTargets[FrameCount];
    Microsoft::WRL::ComPtr<ID3D12Resource> m_depthBuffer;
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_commandAllocator;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;

    UINT m_rtvDescriptorSize = 0;
    UINT m_frameIndex = 0;

    // Synchronization
    Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;
    UINT64 m_fenceValue = 0;
    HANDLE m_fenceEvent = nullptr;

    // Pipeline & Geometry
    Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pso;

    Microsoft::WRL::ComPtr<ID3D12Resource> m_vertexBuffer;
    D3D12_VERTEX_BUFFER_VIEW m_vbView = {};

    Microsoft::WRL::ComPtr<ID3D12Resource> m_indexBuffer;
    D3D12_INDEX_BUFFER_VIEW m_ibView = {};
    UINT m_indexCount = 0;

    Microsoft::WRL::ComPtr<ID3D12Resource> m_constantBuffer;
    uint8_t* m_cbMappedData = nullptr;

    float m_rotationY = 0.0f;
    float m_rotationX = 0.4f;
};
