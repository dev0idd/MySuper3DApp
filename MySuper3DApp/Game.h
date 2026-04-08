#pragma once
#include "Window.h"
#include "Renderer.h"
#include "Paddle.h"
#include "Ball.h"
#include "InputDevice.h"
#include <chrono>
#include <string>
#include "ObstacleBall.h"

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
    void UpdateGame(float deltaTime);
    void CheckCollisions();
    void DrawDashedLine();
    void UpdateScore();

    Window m_window;
    Renderer m_renderer;
    InputDevice m_input;

    Paddle m_leftPaddle;
    Paddle m_rightPaddle;
    Ball m_ball;
    ObstacleBall m_obstacleBall;

    int m_leftScore;
    int m_rightScore;

    std::chrono::time_point<std::chrono::steady_clock> m_prevTime;
    float m_totalTime;
    unsigned int m_frameCount;
    bool m_isRunning;

    float m_screenWidth;
    float m_screenHeight;
};