#pragma once
#include <windows.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize(HWND hWnd, int width, int height);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void Draw();
    void Update(float deltaTime);

private:
    bool CreateDeviceAndSwapChain(HWND hWnd, int width, int height);
    bool CreateRenderTarget();
    bool CreateShaders();
    bool CreateVertexBuffer();
    bool CreateIndexBuffer();
    bool CreateInputLayout();
    bool CreateRasterizerState();

    Microsoft::WRL::ComPtr<ID3D11Device> m_device;
    ID3D11DeviceContext* m_context;
    IDXGISwapChain* m_swapChain;
    ID3D11RenderTargetView* m_rtv;
    ID3D11VertexShader* m_vertexShader;
    ID3D11PixelShader* m_pixelShader;
    ID3D11InputLayout* m_inputLayout;
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    ID3D11RasterizerState* m_rasterizerState;

    int m_width;
    int m_height;
    float m_totalTime;
};