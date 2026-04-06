#include "Renderer.h"
#include "Camera.h"
#include <iostream>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using namespace DirectX;

Renderer::Renderer() : m_context(nullptr), m_swapChain(nullptr), m_rtv(nullptr),
m_depthStencilView(nullptr), m_depthStencilState(nullptr),
m_vertexShader(nullptr), m_pixelShader(nullptr), m_inputLayout(nullptr),
m_constantBuffer(nullptr), m_camera(nullptr), m_width(0), m_height(0)
{
}

Renderer::~Renderer()
{
    Shutdown();
}

bool Renderer::Initialize(HWND hWnd, int width, int height)
{
    m_width = width;
    m_height = height;

    if (!CreateDeviceAndSwapChain(hWnd, width, height))
        return false;

    if (!CreateRenderTarget())
        return false;

    if (!CreateDepthStencil())
        return false;

    if (!CreateShaders())
        return false;

    if (!CreateConstantBuffer())
        return false;

    return true;
}

void Renderer::Shutdown()
{
    if (m_depthStencilState) { m_depthStencilState->Release(); m_depthStencilState = nullptr; }
    if (m_depthStencilView) { m_depthStencilView->Release(); m_depthStencilView = nullptr; }
    if (m_constantBuffer) { m_constantBuffer->Release(); m_constantBuffer = nullptr; }
    if (m_inputLayout) { m_inputLayout->Release(); m_inputLayout = nullptr; }
    if (m_pixelShader) { m_pixelShader->Release(); m_pixelShader = nullptr; }
    if (m_vertexShader) { m_vertexShader->Release(); m_vertexShader = nullptr; }
    if (m_rtv) { m_rtv->Release(); m_rtv = nullptr; }
    if (m_swapChain) { m_swapChain->Release(); m_swapChain = nullptr; }
    if (m_context) { m_context->Release(); m_context = nullptr; }
}

bool Renderer::CreateDeviceAndSwapChain(HWND hWnd, int width, int height)
{
    DXGI_SWAP_CHAIN_DESC swapDesc = {};
    swapDesc.BufferCount = 2;
    swapDesc.BufferDesc.Width = width;
    swapDesc.BufferDesc.Height = height;
    swapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapDesc.OutputWindow = hWnd;
    swapDesc.Windowed = true;
    swapDesc.SampleDesc.Count = 1;
    swapDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    HRESULT res = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0,
        nullptr,
        0,
        D3D11_SDK_VERSION,
        &swapDesc,
        &m_swapChain,
        &m_device,
        nullptr,
        &m_context);

    return SUCCEEDED(res);
}

bool Renderer::CreateRenderTarget()
{
    ID3D11Texture2D* backTex = nullptr;
    HRESULT res = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backTex);
    if (FAILED(res)) return false;

    res = m_device->CreateRenderTargetView(backTex, nullptr, &m_rtv);
    backTex->Release();

    return SUCCEEDED(res);
}

bool Renderer::CreateDepthStencil()
{
    ID3D11Texture2D* depthTexture = nullptr;
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = m_width;
    depthDesc.Height = m_height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.SampleDesc.Quality = 0;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    HRESULT res = m_device->CreateTexture2D(&depthDesc, nullptr, &depthTexture);
    if (FAILED(res)) return false;

    res = m_device->CreateDepthStencilView(depthTexture, nullptr, &m_depthStencilView);
    depthTexture->Release();
    if (FAILED(res)) return false;

    D3D11_DEPTH_STENCIL_DESC dsDesc = {};
    dsDesc.DepthEnable = true;
    dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dsDesc.DepthFunc = D3D11_COMPARISON_LESS;

    res = m_device->CreateDepthStencilState(&dsDesc, &m_depthStencilState);
    return SUCCEEDED(res);
}

bool Renderer::CreateShaders()
{
    const char* vsCode =
        "cbuffer CB { matrix wvp; } struct VSIn { float3 pos : POSITION; float4 col : COLOR; }; "
        "struct PSIn { float4 pos : SV_POSITION; float4 col : COLOR; }; "
        "PSIn VSMain(VSIn input) { PSIn output; output.pos = mul(float4(input.pos,1), wvp); output.col = input.col; return output; }";

    const char* psCode =
        "struct PSIn { float4 pos : SV_POSITION; float4 col : COLOR; }; "
        "float4 PSMain(PSIn input) : SV_Target { return input.col; }";

    ID3DBlob* vsBlob = nullptr, * psBlob = nullptr, * error = nullptr;

    HRESULT res = D3DCompile(vsCode, strlen(vsCode), nullptr, nullptr, nullptr, "VSMain", "vs_5_0",
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &vsBlob, &error);
    if (FAILED(res)) return false;

    res = D3DCompile(psCode, strlen(psCode), nullptr, nullptr, nullptr, "PSMain", "ps_5_0",
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &psBlob, &error);
    if (FAILED(res)) return false;

    m_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &m_vertexShader);
    m_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &m_pixelShader);

    D3D11_INPUT_ELEMENT_DESC layout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    m_device->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &m_inputLayout);

    vsBlob->Release();
    psBlob->Release();

    return true;
}

bool Renderer::CreateConstantBuffer()
{
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.ByteWidth = sizeof(ConstantBuffer);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    HRESULT res = m_device->CreateBuffer(&bufferDesc, nullptr, &m_constantBuffer);
    return SUCCEEDED(res);
}

void Renderer::BeginFrame()
{
    m_context->ClearDepthStencilView(m_depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);

    m_context->OMSetDepthStencilState(m_depthStencilState, 1);
    m_context->OMSetRenderTargets(1, &m_rtv, m_depthStencilView);

    D3D11_VIEWPORT viewport = {};
    viewport.Width = static_cast<float>(m_width);
    viewport.Height = static_cast<float>(m_height);
    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.MinDepth = 0;
    viewport.MaxDepth = 1.0f;

    m_context->RSSetViewports(1, &viewport);
    m_context->IASetInputLayout(m_inputLayout);
    m_context->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_context->VSSetShader(m_vertexShader, nullptr, 0);
    m_context->PSSetShader(m_pixelShader, nullptr, 0);
    m_context->VSSetConstantBuffers(0, 1, &m_constantBuffer);
}

void Renderer::EndFrame()
{
    m_swapChain->Present(1, 0);
}

void Renderer::ClearScreen(float r, float g, float b, float a)
{
    float color[] = { r, g, b, a };
    m_context->ClearRenderTargetView(m_rtv, color);
}

void Renderer::SetWorldMatrix(DirectX::XMMATRIX world)
{
    if (!m_camera) return;

    DirectX::XMMATRIX wvp = world * m_camera->GetViewMatrix() * m_camera->GetProjectionMatrix();
    ConstantBuffer cb;
    cb.WorldViewProj = DirectX::XMMatrixTranspose(wvp);
    m_context->UpdateSubresource(m_constantBuffer, 0, nullptr, &cb, 0, 0);
}

void Renderer::DrawMesh(ID3D11Buffer* vertexBuffer, ID3D11Buffer* indexBuffer, int indexCount)
{
    UINT stride = sizeof(Vertex3D);
    UINT offset = 0;
    m_context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
    m_context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    m_context->DrawIndexed(indexCount, 0, 0);
}