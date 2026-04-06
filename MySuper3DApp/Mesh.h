#pragma once
#include <d3d11.h>
#include <directxmath.h>
#include <vector>
#include "Renderer.h"

class Mesh
{
public:
    Mesh();
    ~Mesh();

    bool CreateSphere(ID3D11Device* device, float radius, DirectX::XMFLOAT4 color);
    void Shutdown();

    ID3D11Buffer* GetVertexBuffer() { return m_vertexBuffer; }
    ID3D11Buffer* GetIndexBuffer() { return m_indexBuffer; }
    int GetIndexCount() { return m_indexCount; }

private:
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_indexCount;
};