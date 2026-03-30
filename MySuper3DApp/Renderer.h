#pragma once
#include <windows.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <vector>

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize(HWND hWnd, int width, int height);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void Update(float deltaTime);

    void DrawRectangle(float x, float y, float width, float height,
        float r, float g, float b, float a);
    void DrawCircle(float centerX, float centerY, float radius,
        float r, float g, float b, float a);
    void DrawDashedLine(float x1, float y1, float x2, float y2,
        float r, float g, float b, float a);
    void ClearScreen(float r, float g, float b, float a);

private:
    bool CreateDeviceAndSwapChain(HWND hWnd, int width, int height);
    bool CreateRenderTarget();
    bool CreateShaders();
    bool CreateDynamicVertexBuffer(int maxVertices);
    void FlushBatch();

    struct Vertex
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT4 color;
    };

    Microsoft::WRL::ComPtr<ID3D11Device> m_device;
    ID3D11DeviceContext* m_context;
    IDXGISwapChain* m_swapChain;
    ID3D11RenderTargetView* m_rtv;
    ID3D11VertexShader* m_vertexShader;
    ID3D11PixelShader* m_pixelShader;
    ID3D11InputLayout* m_inputLayout;
    ID3D11Buffer* m_dynamicVertexBuffer;

    int m_width;
    int m_height;
    float m_totalTime;

    std::vector<Vertex> m_vertexBatch;
    static const int MAX_BATCH_SIZE = 10000;
};