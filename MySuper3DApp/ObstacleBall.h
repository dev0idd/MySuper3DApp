#pragma once
#include <directxmath.h>

class ObstacleBall
{
public:
    ObstacleBall();
    ~ObstacleBall();

    void Initialize(float centerX, float centerY, float orbitRadius, float radius, float speed);
    void Update(float deltaTime);
    void Draw();

    DirectX::XMFLOAT2 GetPosition() const { return m_position; }
    float GetRadius() const { return m_radius; }

private:
    DirectX::XMFLOAT2 m_center;
    DirectX::XMFLOAT2 m_position;
    float m_orbitRadius;
    float m_radius;
    float m_angle; 
    float m_speed;
};