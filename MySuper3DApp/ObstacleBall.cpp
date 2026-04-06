#include "ObstacleBall.h"
#include <cmath>

ObstacleBall::ObstacleBall()
    : m_center(400, 400), m_position(400, 400),
    m_orbitRadius(150), m_radius(12), m_angle(0), m_speed(2.0f)
{
}

ObstacleBall::~ObstacleBall()
{
}

void ObstacleBall::Initialize(float centerX, float centerY, float orbitRadius, float radius, float speed)
{
    m_center = DirectX::XMFLOAT2(centerX, centerY);
    m_orbitRadius = orbitRadius;
    m_radius = radius;
    m_speed = speed;
    m_angle = 0;

    m_position.x = m_center.x + m_orbitRadius;
    m_position.y = m_center.y;
}

void ObstacleBall::Update(float deltaTime)
{
    m_angle += m_speed * deltaTime;

    m_position.x = m_center.x + cosf(m_angle) * m_orbitRadius;
    m_position.y = m_center.y + sinf(m_angle) * m_orbitRadius;
}