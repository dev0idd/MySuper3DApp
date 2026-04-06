#pragma once
#include <directxmath.h>

class Ball
{
public:
    Ball();
    ~Ball();

    bool CheckCollisionWithObstacle(const DirectX::XMFLOAT2& obstaclePos, float obstacleRadius);

    void Initialize(float screenWidth, float screenHeight);
    void Update(float deltaTime);
    void Reset();
    void SetPosition(float x, float y) { m_position = DirectX::XMFLOAT2(x, y); }

    DirectX::XMFLOAT2 GetPosition() const { return m_position; }
    float GetRadius() const { return m_radius; }
    DirectX::XMFLOAT2 GetVelocity() const { return m_velocity; }
    void SetVelocity(float x, float y) { m_velocity = DirectX::XMFLOAT2(x, y); }
    void IncreaseSpeed(float multiplier) {
        m_velocity.x *= multiplier;
        m_velocity.y *= multiplier;
    }

private:
    DirectX::XMFLOAT2 m_position;
    DirectX::XMFLOAT2 m_velocity;
    float m_radius;
    float m_screenWidth;
    float m_screenHeight;
    float m_baseSpeed;
};