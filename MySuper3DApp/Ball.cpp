#include "Ball.h"
#include <random>

Ball::Ball() : m_position(400, 400), m_velocity(300, 200), m_radius(10),
m_screenWidth(800), m_screenHeight(800), m_baseSpeed(300)
{
}

Ball::~Ball()
{
}

void Ball::Initialize(float screenWidth, float screenHeight)
{
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    Reset();
}

void Ball::Update(float deltaTime)
{
    m_position.x += m_velocity.x * deltaTime;
    m_position.y += m_velocity.y * deltaTime;

    if (m_position.y - m_radius <= 0 || m_position.y + m_radius >= m_screenHeight)
    {
        m_velocity.y = -m_velocity.y;
        if (m_position.y - m_radius <= 0)
            m_position.y = m_radius;
        if (m_position.y + m_radius >= m_screenHeight)
            m_position.y = m_screenHeight - m_radius;
    }
}

void Ball::Reset()
{
    m_position.x = m_screenWidth / 2;
    m_position.y = m_screenHeight / 2;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> angleDist(-0.5f, 0.5f);
    std::uniform_int_distribution<int> dirDist(0, 1);

    float angle = angleDist(gen);
    float speed = m_baseSpeed;

    float direction = (dirDist(gen) == 0) ? -1.0f : 1.0f;

    m_velocity.x = direction * speed * cos(angle);
    m_velocity.y = speed * sin(angle);
}