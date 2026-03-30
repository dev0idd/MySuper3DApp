#include "Paddle.h"
#include <cmath>

Paddle::Paddle() : m_position(0, 0), m_width(20), m_height(100), m_speed(500), m_screenHeight(800)
{
}

Paddle::~Paddle()
{
}

void Paddle::Initialize(float x, float y, float width, float height, float screenHeight)
{
    m_position.x = x;
    m_position.y = y;
    m_width = width;
    m_height = height;
    m_screenHeight = screenHeight;
}

void Paddle::Update(float deltaTime, float moveDirection)
{
    m_position.y += moveDirection * m_speed * deltaTime;

    if (m_position.y - m_height / 2 < 0)
        m_position.y = m_height / 2;
    if (m_position.y + m_height / 2 > m_screenHeight)
        m_position.y = m_screenHeight - m_height / 2;
}

void Paddle::Draw(float screenWidth, float screenHeight)
{
}