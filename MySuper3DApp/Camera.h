#pragma once
#include <windows.h>
#include <directxmath.h>

using namespace DirectX;

class Camera
{
public:
    enum CameraMode { ORBITAL_MODE, FPS_MODE };

    Camera();
    ~Camera();

    void Initialize(float aspectRatio);
    void Update(HWND hWnd, float deltaTime);
    void ToggleProjection();
    void ToggleMode();

    XMMATRIX GetViewMatrix() const { return m_viewMatrix; }
    XMMATRIX GetProjectionMatrix() const { return m_projectionMatrix; }

private:
    void UpdateProjection();
    void UpdateOrbital(HWND hWnd);
    void UpdateFPS(HWND hWnd, float deltaTime);

    XMFLOAT3 m_position;
    XMFLOAT3 m_target;
    float m_yaw;
    float m_pitch;
    float m_aspectRatio;

    XMMATRIX m_viewMatrix;
    XMMATRIX m_projectionMatrix;

    bool m_isPerspective;
    float m_fov;
    float m_nearPlane;
    float m_farPlane;

    float m_orbitDistance;

    XMFLOAT3 m_fpsPosition;
    XMFLOAT3 m_fpsForward;
    XMFLOAT3 m_fpsRight;

    CameraMode m_mode;
};