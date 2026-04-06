#include "Mesh.h"
#include <cmath>

Mesh::Mesh() : m_vertexBuffer(nullptr), m_indexBuffer(nullptr), m_indexCount(0)
{
}

Mesh::~Mesh()
{
    Shutdown();
}

bool Mesh::CreateSphere(ID3D11Device* device, float radius, DirectX::XMFLOAT4 color)
{
    std::vector<Vertex3D> vertices;
    std::vector<int> indices;

    const int slices = 32;
    const int stacks = 32;

    for (int i = 0; i <= stacks; i++)
    {
        float phi = 3.14159f * i / stacks;
        float y = radius * cosf(phi);
        float r = radius * sinf(phi);

        for (int j = 0; j <= slices; j++)
        {
            float theta = 6.28318f * j / slices;
            float x = r * cosf(theta);
            float z = r * sinf(theta);
            vertices.push_back({ DirectX::XMFLOAT3(x, y, z), color });
        }
    }

    for (int i = 0; i < stacks; i++)
    {
        for (int j = 0; j < slices; j++)
        {
            int first = i * (slices + 1) + j;
            int second = first + slices + 1;

            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);

            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }

    m_indexCount = (int)indices.size();

    D3D11_BUFFER_DESC vbd = {};
    vbd.Usage = D3D11_USAGE_DEFAULT;
    vbd.ByteWidth = (UINT)(vertices.size() * sizeof(Vertex3D));
    vbd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA vsd = { vertices.data(), 0, 0 };
    if (FAILED(device->CreateBuffer(&vbd, &vsd, &m_vertexBuffer))) return false;

    D3D11_BUFFER_DESC ibd = {};
    ibd.Usage = D3D11_USAGE_DEFAULT;
    ibd.ByteWidth = (UINT)(indices.size() * sizeof(int));
    ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
    D3D11_SUBRESOURCE_DATA isd = { indices.data(), 0, 0 };
    if (FAILED(device->CreateBuffer(&ibd, &isd, &m_indexBuffer))) return false;

    return true;
}

void Mesh::Shutdown()
{
    if (m_vertexBuffer) { m_vertexBuffer->Release(); m_vertexBuffer = nullptr; }
    if (m_indexBuffer) { m_indexBuffer->Release(); m_indexBuffer = nullptr; }
    m_indexCount = 0;
}