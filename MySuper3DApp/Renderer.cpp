#include "Renderer.h"
#include <iostream>
#include <cmath>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxguid.lib")

Renderer::Renderer() : m_context(nullptr), m_swapChain(nullptr), m_rtv(nullptr),
m_vertexShader(nullptr), m_pixelShader(nullptr), m_inputLayout(nullptr),
m_dynamicVertexBuffer(nullptr), m_width(0), m_height(0), m_totalTime(0.0f)
{
    m_vertexBatch.reserve(MAX_BATCH_SIZE);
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

    return true;
}

void Renderer::Shutdown()
{
    if (m_dynamicVertexBuffer) m_dynamicVertexBuffer->Release();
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

    ID3DBlob* pixelBC = nullptr;
    ID3DBlob* errorPixelCode = nullptr;
    res = D3DCompileFromFile(shaderPath,
        nullptr,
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

    D3D11_INPUT_ELEMENT_DESC inputElements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };

    res = m_device->CreateInputLayout(
        inputElements,
        2,
        vertexBC->GetBufferPointer(),
        vertexBC->GetBufferSize(),
        &m_inputLayout);

    vertexBC->Release();
    pixelBC->Release();

    return SUCCEEDED(res);
}

void Renderer::BeginFrame()
{
    m_context->ClearState();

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

    m_vertexBatch.clear();
}

void Renderer::Update(float deltaTime)
{
    m_totalTime += deltaTime;
    if (m_totalTime > 1.0f)
        m_totalTime -= 1.0f;
}

void Renderer::EndFrame()
{
    FlushBatch();
    m_swapChain->Present(1, 0);
}

void Renderer::ClearScreen(float r, float g, float b, float a)
{
    float color[] = { r, g, b, a };
    m_context->ClearRenderTargetView(m_rtv, color);
    m_context->OMSetRenderTargets(1, &m_rtv, nullptr);
}

void Renderer::DrawRectangle(float x, float y, float width, float height,
    float r, float g, float b, float a)
{
    float left = (x / m_width) * 2.0f - 1.0f;
    float right = ((x + width) / m_width) * 2.0f - 1.0f;
    float top = 1.0f - (y / m_height) * 2.0f;
    float bottom = 1.0f - ((y + height) / m_height) * 2.0f;

    DirectX::XMFLOAT4 colorVec(r, g, b, a);

    Vertex vertices[6] = {
        { DirectX::XMFLOAT3(left, top, 0.0f), colorVec },
        { DirectX::XMFLOAT3(right, top, 0.0f), colorVec },
        { DirectX::XMFLOAT3(left, bottom, 0.0f), colorVec },
        { DirectX::XMFLOAT3(right, top, 0.0f), colorVec },
        { DirectX::XMFLOAT3(right, bottom, 0.0f), colorVec },
        { DirectX::XMFLOAT3(left, bottom, 0.0f), colorVec }
    };

    for (int i = 0; i < 6; i++)
    {
        m_vertexBatch.push_back(vertices[i]);
    }

    if (m_vertexBatch.size() >= MAX_BATCH_SIZE - 6)
    {
        FlushBatch();
    }
}

void Renderer::DrawCircle(float centerX, float centerY, float radius,
    float r, float g, float b, float a)
{
    const int segments = 24;
    DirectX::XMFLOAT4 colorVec(r, g, b, a);

    float centerNDC_X = (centerX / m_width) * 2.0f - 1.0f;
    float centerNDC_Y = 1.0f - (centerY / m_height) * 2.0f;
    float radiusNDC_X = (radius / m_width) * 2.0f;
    float radiusNDC_Y = (radius / m_height) * 2.0f;

    for (int i = 0; i < segments; i++)
    {
        float angle1 = (float)i / segments * 2.0f * 3.14159f;
        float angle2 = (float)(i + 1) / segments * 2.0f * 3.14159f;

        float x1 = centerNDC_X + cosf(angle1) * radiusNDC_X;
        float y1 = centerNDC_Y + sinf(angle1) * radiusNDC_Y;
        float x2 = centerNDC_X + cosf(angle2) * radiusNDC_X;
        float y2 = centerNDC_Y + sinf(angle2) * radiusNDC_Y;

        Vertex vertices[3] = {
            { DirectX::XMFLOAT3(centerNDC_X, centerNDC_Y, 0.0f), colorVec },
            { DirectX::XMFLOAT3(x1, y1, 0.0f), colorVec },
            { DirectX::XMFLOAT3(x2, y2, 0.0f), colorVec }
        };

        for (int j = 0; j < 3; j++)
        {
            m_vertexBatch.push_back(vertices[j]);
        }
    }
}

void Renderer::DrawDashedLine(float x1, float y1, float x2, float y2,
    float r, float g, float b, float a)
{
    DrawRectangle(x1, y1 - 2, x2 - x1, 4, r, g, b, a);
}

void Renderer::FlushBatch()
{
    if (m_vertexBatch.empty()) return;

    if (!m_dynamicVertexBuffer || m_vertexBatch.size() * sizeof(Vertex) > 100000)
    {
        if (m_dynamicVertexBuffer) m_dynamicVertexBuffer->Release();

        D3D11_BUFFER_DESC bufferDesc = {};
        bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        bufferDesc.ByteWidth = m_vertexBatch.size() * sizeof(Vertex);
        bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        m_device->CreateBuffer(&bufferDesc, nullptr, &m_dynamicVertexBuffer);
    }

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT res = m_context->Map(m_dynamicVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(res))
    {
        memcpy(mappedResource.pData, m_vertexBatch.data(), m_vertexBatch.size() * sizeof(Vertex));
        m_context->Unmap(m_dynamicVertexBuffer, 0);

        UINT stride = sizeof(Vertex);
        UINT offset = 0;

        m_context->IASetVertexBuffers(0, 1, &m_dynamicVertexBuffer, &stride, &offset);
        m_context->Draw(m_vertexBatch.size(), 0);
    }

    m_vertexBatch.clear();
}