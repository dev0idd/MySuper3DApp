#pragma once
#include "Window.h"
#include "Renderer.h"
#include <chrono>

class Game
{
public:
    Game();
    ~Game();

    bool Initialize(HINSTANCE hInstance);
    void Run();
    void Shutdown();

private:
    void CalculateFrameStats();

    Window m_window;
    Renderer m_renderer;

    std::chrono::time_point<std::chrono::steady_clock> m_prevTime;
    float m_totalTime;
    unsigned int m_frameCount;
    bool m_isRunning;
};