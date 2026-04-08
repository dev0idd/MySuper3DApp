#pragma once
#include <directxmath.h>

class Paddle
{
public:
    Paddle();
    ~Paddle();

    void Initialize(float x, float y, float width, float height, float screenHeight);
    void Update(float deltaTime, float moveDirection);
    void Draw(float screenWidth, float screenHeight);

    DirectX::XMFLOAT2 GetPosition() const { return m_position; }
    float GetWidth() const { return m_width; }
    float GetHeight() const { return m_height; }
    void SetPosition(float y) { m_position.y = y; }

private:
    DirectX::XMFLOAT2 m_position;
    float m_width;
    float m_height;
    float m_speed;
    float m_screenHeight;
};