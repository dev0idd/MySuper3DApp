#pragma once
#include "Window.h"
#include "Renderer.h"
#include "Camera.h"
#include <chrono>
#include <vector>

class GameObject;
class Mesh;

class Game
{
public:
    Game();
    ~Game();

    bool Initialize(HINSTANCE hInstance);
    void Run();
    void Shutdown();

    Window* GetWindow() { return &m_window; }

private:
    void CalculateFrameStats();
    void CreateSolarSystem();
    void Update(float deltaTime);
    void Render();

    Window m_window;
    Renderer m_renderer;
    Camera m_camera;

    std::vector<class GameObject*> m_objects;
    std::vector<class Mesh*> m_meshes;

    std::chrono::time_point<std::chrono::steady_clock> m_prevTime;
    float m_totalTime;
    unsigned int m_frameCount;
    bool m_isRunning;

    float m_screenWidth;
    float m_screenHeight;
};