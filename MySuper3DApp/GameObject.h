#pragma once
#include <directxmath.h>
#include <vector>

using namespace DirectX;

class GameObject
{
public:
    GameObject();
    ~GameObject();

    void Initialize(float radius, float orbitRadius, float orbitSpeed, float selfRotSpeed, XMFLOAT4 color);
    void Update(float deltaTime);
    void SetParent(GameObject* parent) { m_parent = parent; }
    void AddMoon(GameObject* moon);

    XMMATRIX GetWorldMatrix() const;
    XMFLOAT4 GetColor() const { return m_color; }
    XMFLOAT3 GetPosition() const { return m_transform.Position; }
    float GetRadius() const { return m_radius; }

private:
    struct Transform
    {
        XMFLOAT3 Position;
        XMFLOAT3 Rotation;
        XMFLOAT3 Scale;
    };

    Transform m_transform;
    float m_radius;
    float m_orbitRadius;
    float m_orbitAngle;
    float m_orbitSpeed;
    float m_selfRotSpeed;
    XMFLOAT4 m_color;

    GameObject* m_parent;
    std::vector<GameObject*> m_moons;
};