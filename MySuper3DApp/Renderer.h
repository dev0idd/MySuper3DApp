#pragma once
#include <windows.h>
#include <wrl.h>
#include <d3d11.h>
#include <directxmath.h>
#include <vector>

class Camera;

struct Vertex3D
{
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT4 Color;
};

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize(HWND hWnd, int width, int height);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void ClearScreen(float r, float g, float b, float a);

    void SetCamera(Camera* camera) { m_camera = camera; }

    void SetWorldMatrix(DirectX::XMMATRIX world);
    void DrawMesh(ID3D11Buffer* vertexBuffer, ID3D11Buffer* indexBuffer, int indexCount);

    ID3D11Device* GetDevice() { return m_device.Get(); }
    ID3D11DeviceContext* GetContext() { return m_context; }

private:
    bool CreateDeviceAndSwapChain(HWND hWnd, int width, int height);
    bool CreateRenderTarget();
    bool CreateDepthStencil();
    bool CreateShaders();
    bool CreateConstantBuffer();

    struct ConstantBuffer
    {
        DirectX::XMMATRIX WorldViewProj;
    };

    Microsoft::WRL::ComPtr<ID3D11Device> m_device;
    ID3D11DeviceContext* m_context;
    IDXGISwapChain* m_swapChain;
    ID3D11RenderTargetView* m_rtv;
    ID3D11DepthStencilView* m_depthStencilView;
    ID3D11DepthStencilState* m_depthStencilState;
    ID3D11VertexShader* m_vertexShader;
    ID3D11PixelShader* m_pixelShader;
    ID3D11InputLayout* m_inputLayout;
    ID3D11Buffer* m_constantBuffer;

    Camera* m_camera;
    int m_width;
    int m_height;
};