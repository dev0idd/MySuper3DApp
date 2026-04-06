#include "Camera.h"

Camera::Camera()
    : m_position(0, 5, -15), m_target(0, 0, 0),
    m_yaw(-0.785f), m_pitch(0.523f),
    m_aspectRatio(1.0f), m_isPerspective(true),
    m_fov(0.785f), m_nearPlane(0.1f), m_farPlane(1000.0f),
    m_orbitDistance(15), m_fpsPosition(0, 2, -10),
    m_mode(ORBITAL_MODE)
{
}

Camera::~Camera()
{
}

void Camera::Initialize(float aspectRatio)
{
    m_aspectRatio = aspectRatio;
    UpdateProjection();
}

void Camera::Update(HWND hWnd, float deltaTime)
{
    if (m_mode == ORBITAL_MODE)
        UpdateOrbital(hWnd);
    else
        UpdateFPS(hWnd, deltaTime);
}

void Camera::ToggleMode()
{
    if (m_mode == ORBITAL_MODE)
    {
        m_mode = FPS_MODE;
        m_fpsPosition = m_position;
        m_yaw = -0.785f;
        m_pitch = 0.523f;
    }
    else
    {
        m_mode = ORBITAL_MODE;
        m_orbitDistance = 15;
    }
}

void Camera::UpdateOrbital(HWND hWnd)
{
    POINT mousePos;
    GetCursorPos(&mousePos);
    static POINT center = { 400, 400 };
    static bool firstRun = true;

    if (firstRun) {
        SetCursorPos(center.x, center.y);
        firstRun = false;
    }

    float dx = (float)(mousePos.x - center.x) * 0.005f;
    float dy = (float)(mousePos.y - center.y) * 0.005f;

    m_yaw += dx;
    m_pitch -= dy;

    if (m_pitch > 1.47f) m_pitch = 1.47f;
    if (m_pitch < -1.47f) m_pitch = -1.47f;

    SetCursorPos(center.x, center.y);

    float x = sinf(m_yaw) * cosf(m_pitch) * m_orbitDistance;
    float y = sinf(m_pitch) * m_orbitDistance;
    float z = cosf(m_yaw) * cosf(m_pitch) * m_orbitDistance;

    m_position = XMFLOAT3(x, y, z);
    m_target = XMFLOAT3(0, 0, 0);

    m_viewMatrix = XMMatrixLookAtLH(
        XMLoadFloat3(&m_position),
        XMLoadFloat3(&m_target),
        XMVectorSet(0, 1, 0, 0)
    );
}

void Camera::UpdateFPS(HWND hWnd, float deltaTime)
{
    POINT mousePos;
    GetCursorPos(&mousePos);
    static POINT center = { 400, 400 };
    static bool firstRun = true;

    if (firstRun) {
        SetCursorPos(center.x, center.y);
        firstRun = false;
    }

    float dx = (float)(mousePos.x - center.x) * 0.002f;
    float dy = (float)(mousePos.y - center.y) * 0.002f;

    m_yaw += dx;
    m_pitch -= dy;

    if (m_pitch > 1.47f) m_pitch = 1.47f;
    if (m_pitch < -1.47f) m_pitch = -1.47f;

    SetCursorPos(center.x, center.y);

    float speed = 8.0f * deltaTime;

    XMFLOAT3 forward = XMFLOAT3(sinf(m_yaw), 0, cosf(m_yaw));
    XMFLOAT3 right = XMFLOAT3(cosf(m_yaw), 0, -sinf(m_yaw));

    if (GetAsyncKeyState('W') & 0x8000) {
        m_fpsPosition.x += forward.x * speed;
        m_fpsPosition.z += forward.z * speed;
    }
    if (GetAsyncKeyState('S') & 0x8000) {
        m_fpsPosition.x -= forward.x * speed;
        m_fpsPosition.z -= forward.z * speed;
    }
    if (GetAsyncKeyState('D') & 0x8000) {
        m_fpsPosition.x += right.x * speed;
        m_fpsPosition.z += right.z * speed;
    }
    if (GetAsyncKeyState('A') & 0x8000) {
        m_fpsPosition.x -= right.x * speed;
        m_fpsPosition.z -= right.z * speed;
    }
    if (GetAsyncKeyState('E') & 0x8000) {
        m_fpsPosition.y += speed;
    }
    if (GetAsyncKeyState('Q') & 0x8000) {
        m_fpsPosition.y -= speed;
    }

    XMFLOAT3 lookAt;
    lookAt.x = m_fpsPosition.x + sinf(m_yaw) * cosf(m_pitch);
    lookAt.y = m_fpsPosition.y + sinf(m_pitch);
    lookAt.z = m_fpsPosition.z + cosf(m_yaw) * cosf(m_pitch);

    m_position = m_fpsPosition;

    m_viewMatrix = XMMatrixLookAtLH(
        XMLoadFloat3(&m_position),
        XMLoadFloat3(&lookAt),
        XMVectorSet(0, 1, 0, 0)
    );
}

void Camera::ToggleProjection()
{
    m_isPerspective = !m_isPerspective;
    UpdateProjection();
}

void Camera::UpdateProjection()
{
    if (m_isPerspective) {
        m_projectionMatrix = XMMatrixPerspectiveFovLH(m_fov, m_aspectRatio, m_nearPlane, m_farPlane);
    }
    else {
        float orthoSize = 8.0f;
        m_projectionMatrix = XMMatrixOrthographicLH(orthoSize * m_aspectRatio, orthoSize, m_nearPlane, m_farPlane);
    }
}