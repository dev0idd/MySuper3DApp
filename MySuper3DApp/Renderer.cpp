#include "Renderer.h"
#include <iostream>
#include <fstream>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxguid.lib")

Renderer::Renderer() : m_context(nullptr), m_swapChain(nullptr), m_rtv(nullptr),
m_vertexShader(nullptr), m_pixelShader(nullptr), m_inputLayout(nullptr),
m_vertexBuffer(nullptr), m_indexBuffer(nullptr), m_rasterizerState(nullptr),
m_width(0), m_height(0), m_totalTime(0.0f)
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

    if (!CreateShaders())
        return false;

    if (!CreateVertexBuffer())
        return false;

    if (!CreateIndexBuffer())
        return false;

    if (!CreateInputLayout())
        return false;

    if (!CreateRasterizerState())
        return false;

    return true;
}

void Renderer::Shutdown()
{
    if (m_rasterizerState) m_rasterizerState->Release();
    if (m_indexBuffer) m_indexBuffer->Release();
    if (m_vertexBuffer) m_vertexBuffer->Release();
    if (m_inputLayout) m_inputLayout->Release();
    if (m_pixelShader) m_pixelShader->Release();
    if (m_vertexShader) m_vertexShader->Release();
    if (m_rtv) m_rtv->Release();
    if (m_swapChain) m_swapChain->Release();
    if (m_context) m_context->Release();
}

bool Renderer::CreateDeviceAndSwapChain(HWND hWnd, int width, int height)
{
    D3D_FEATURE_LEVEL featureLevel[] = { D3D_FEATURE_LEVEL_11_1 };

    DXGI_SWAP_CHAIN_DESC swapDesc = {};
    swapDesc.BufferCount = 2;
    swapDesc.BufferDesc.Width = width;
    swapDesc.BufferDesc.Height = height;
    swapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapDesc.BufferDesc.RefreshRate.Numerator = 60;
    swapDesc.BufferDesc.RefreshRate.Denominator = 1;
    swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapDesc.OutputWindow = hWnd;
    swapDesc.Windowed = true;
    swapDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    swapDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    swapDesc.SampleDesc.Count = 1;
    swapDesc.SampleDesc.Quality = 0;

    HRESULT res = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        D3D11_CREATE_DEVICE_DEBUG,
        featureLevel,
        1,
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

bool Renderer::CreateShaders()
{
    LPCWSTR shaderPath = L"./Shaders/MyVeryFirstShader.hlsl";

    // Vertex shader
    ID3DBlob* vertexBC = nullptr;
    ID3DBlob* errorVertexCode = nullptr;
    HRESULT res = D3DCompileFromFile(shaderPath,
        nullptr,
        nullptr,
        "VSMain",
        "vs_5_0",
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
        0,
        &vertexBC,
        &errorVertexCode);

    if (FAILED(res))
    {
        if (errorVertexCode)
        {
            char* compileErrors = (char*)(errorVertexCode->GetBufferPointer());
            std::cout << compileErrors << std::endl;
        }
        return false;
    }

    res = m_device->CreateVertexShader(
        vertexBC->GetBufferPointer(),
        vertexBC->GetBufferSize(),
        nullptr,
        &m_vertexShader);

    // Pixel shader with macros
    D3D_SHADER_MACRO shaderMacros[] = { "TEST", "1", "TCOLOR", "float4(0.0f, 1.0f, 0.0f, 1.0f)", nullptr, nullptr };

    ID3DBlob* pixelBC = nullptr;
    ID3DBlob* errorPixelCode = nullptr;
    res = D3DCompileFromFile(shaderPath,
        shaderMacros,
        nullptr,
        "PSMain",
        "ps_5_0",
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
        0,
        &pixelBC,
        &errorPixelCode);

    if (FAILED(res))
    {
        if (errorPixelCode)
        {
            char* compileErrors = (char*)(errorPixelCode->GetBufferPointer());
            std::cout << compileErrors << std::endl;
        }
        vertexBC->Release();
        return false;
    }

    res = m_device->CreatePixelShader(
        pixelBC->GetBufferPointer(),
        pixelBC->GetBufferSize(),
        nullptr,
        &m_pixelShader);

    // Store vertex bytecode for input layout
    vertexBC->Release();
    pixelBC->Release();

    return SUCCEEDED(res);
}

bool Renderer::CreateVertexBuffer()
{
    DirectX::XMFLOAT4 points[8] = {
        DirectX::XMFLOAT4(0.5f, 0.5f, 0.5f, 1.0f),    DirectX::XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f),
        DirectX::XMFLOAT4(-0.5f, -0.5f, 0.5f, 1.0f),   DirectX::XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f),
        DirectX::XMFLOAT4(0.5f, -0.5f, 0.5f, 1.0f),    DirectX::XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f),
        DirectX::XMFLOAT4(-0.5f, 0.5f, 0.5f, 1.0f),    DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
    };

    D3D11_BUFFER_DESC vertexBufDesc = {};
    vertexBufDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufDesc.ByteWidth = sizeof(DirectX::XMFLOAT4) * 8;

    D3D11_SUBRESOURCE_DATA vertexData = {};
    vertexData.pSysMem = points;

    HRESULT res = m_device->CreateBuffer(&vertexBufDesc, &vertexData, &m_vertexBuffer);
    return SUCCEEDED(res);
}

bool Renderer::CreateIndexBuffer()
{
    int indices[] = { 0,1,2, 1,0,3 };

    D3D11_BUFFER_DESC indexBufDesc = {};
    indexBufDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufDesc.ByteWidth = sizeof(int) * 6;

    D3D11_SUBRESOURCE_DATA indexData = {};
    indexData.pSysMem = indices;

    HRESULT res = m_device->CreateBuffer(&indexBufDesc, &indexData, &m_indexBuffer);
    return SUCCEEDED(res);
}

bool Renderer::CreateInputLayout()
{
    D3D11_INPUT_ELEMENT_DESC inputElements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };

    // Recompile vertex shader to get bytecode for input layout
    LPCWSTR shaderPath = L"./Shaders/MyVeryFirstShader.hlsl";
    ID3DBlob* vertexBC = nullptr;
    HRESULT res = D3DCompileFromFile(shaderPath,
        nullptr,
        nullptr,
        "VSMain",
        "vs_5_0",
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
        0,
        &vertexBC,
        nullptr);

    if (FAILED(res)) return false;

    res = m_device->CreateInputLayout(
        inputElements,
        2,
        vertexBC->GetBufferPointer(),
        vertexBC->GetBufferSize(),
        &m_inputLayout);

    vertexBC->Release();
    return SUCCEEDED(res);
}

bool Renderer::CreateRasterizerState()
{
    CD3D11_RASTERIZER_DESC rastDesc = {};
    rastDesc.CullMode = D3D11_CULL_NONE;
    rastDesc.FillMode = D3D11_FILL_SOLID;

    HRESULT res = m_device->CreateRasterizerState(&rastDesc, &m_rasterizerState);
    return SUCCEEDED(res);
}

void Renderer::BeginFrame()
{
    m_context->ClearState();
    m_context->RSSetState(m_rasterizerState);

    D3D11_VIEWPORT viewport = {};
    viewport.Width = static_cast<float>(m_width);
    viewport.Height = static_cast<float>(m_height);
    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.MinDepth = 0;
    viewport.MaxDepth = 1.0f;

    m_context->RSSetViewports(1, &viewport);
}

void Renderer::Draw()
{
    UINT strides[] = { 32 };
    UINT offsets[] = { 0 };

    m_context->IASetInputLayout(m_inputLayout);
    m_context->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_context->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    m_context->IASetVertexBuffers(0, 1, &m_vertexBuffer, strides, offsets);
    m_context->VSSetShader(m_vertexShader, nullptr, 0);
    m_context->PSSetShader(m_pixelShader, nullptr, 0);

    m_context->DrawIndexed(6, 0, 0);
}

void Renderer::Update(float deltaTime)
{
    m_totalTime += deltaTime;
    if (m_totalTime > 1.0f)
        m_totalTime -= 1.0f;
}

void Renderer::EndFrame()
{
    float color[] = { m_totalTime, 0.1f, 0.1f, 1.0f };
    m_context->ClearRenderTargetView(m_rtv, color);
    m_context->OMSetRenderTargets(1, &m_rtv, nullptr);

    Draw();

    m_context->OMSetRenderTargets(0, nullptr, nullptr);
    m_swapChain->Present(1, 0);
}