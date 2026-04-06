#include "GameObject.h"
#include <cmath>

GameObject::GameObject()
    : m_transform{ {0,0,0}, {0,0,0}, {1,1,1} },
    m_radius(1.0f), m_orbitRadius(0), m_orbitAngle(0),
    m_orbitSpeed(1.0f), m_selfRotSpeed(1.0f),
    m_color(1, 1, 1, 1), m_parent(nullptr)
{
}

GameObject::~GameObject()
{
}

void GameObject::Initialize(float radius, float orbitRadius, float orbitSpeed,
    float selfRotSpeed, XMFLOAT4 color)
{
    m_radius = radius;
    m_orbitRadius = orbitRadius;
    m_orbitSpeed = orbitSpeed;
    m_selfRotSpeed = selfRotSpeed;
    m_color = color;
    m_transform.Scale = XMFLOAT3(radius, radius, radius);
}

void GameObject::Update(float deltaTime)
{
    if (m_parent)
    {
        m_orbitAngle += m_orbitSpeed * deltaTime;
        if (m_orbitAngle > XM_2PI) m_orbitAngle -= XM_2PI;

        XMFLOAT3 parentPos = m_parent->GetPosition();
        m_transform.Position.x = parentPos.x + cosf(m_orbitAngle) * m_orbitRadius;
        m_transform.Position.z = parentPos.z + sinf(m_orbitAngle) * m_orbitRadius;
        m_transform.Position.y = parentPos.y;
    }

    m_transform.Rotation.y += m_selfRotSpeed * deltaTime;
    if (m_transform.Rotation.y > XM_2PI) m_transform.Rotation.y -= XM_2PI;

    for (auto moon : m_moons)
    {
        moon->Update(deltaTime);
    }
}

XMMATRIX GameObject::GetWorldMatrix() const
{
    XMMATRIX scale = XMMatrixScaling(m_transform.Scale.x, m_transform.Scale.y, m_transform.Scale.z);
    XMMATRIX rot = XMMatrixRotationRollPitchYaw(m_transform.Rotation.x, m_transform.Rotation.y, m_transform.Rotation.z);
    XMMATRIX trans = XMMatrixTranslation(m_transform.Position.x, m_transform.Position.y, m_transform.Position.z);
    return scale * rot * trans;
}

void GameObject::AddMoon(GameObject* moon)
{
    m_moons.push_back(moon);
    moon->SetParent(this);
}