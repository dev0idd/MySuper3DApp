#include "Game.h"

Game::Game() : m_totalTime(0.0f), m_frameCount(0), m_isRunning(true)
{
    m_prevTime = std::chrono::steady_clock::now();
}

Game::~Game()
{
    Shutdown();
}

bool Game::Initialize(HINSTANCE hInstance)
{
    if (!m_window.Initialize(hInstance, 800, 800, L"My3DApp"))
        return false;

    if (!m_renderer.Initialize(m_window.GetHandle(), m_window.GetWidth(), m_window.GetHeight()))
        return false;

    return true;
}

void Game::Run()
{
    while (m_isRunning)
    {
        m_window.ProcessMessages();
        m_isRunning = m_window.IsRunning();

        if (!m_isRunning)
            break;

        auto curTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration_cast<std::chrono::microseconds>(curTime - m_prevTime).count() / 1000000.0f;
        m_prevTime = curTime;

        m_renderer.Update(deltaTime);
        m_renderer.BeginFrame();
        m_renderer.EndFrame();

        CalculateFrameStats();
    }
}

void Game::Shutdown()
{
    m_renderer.Shutdown();
    m_window.Shutdown();
}

void Game::CalculateFrameStats()
{
    auto curTime = std::chrono::steady_clock::now();
    float deltaTime = std::chrono::duration_cast<std::chrono::microseconds>(curTime - m_prevTime).count() / 1000000.0f;

    m_totalTime += deltaTime;
    m_frameCount++;

    if (m_totalTime > 1.0f)
    {
        float fps = m_frameCount / m_totalTime;

        WCHAR text[256];
        swprintf_s(text, TEXT("FPS: %f"), fps);
        SetWindowText(m_window.GetHandle(), text);

        m_totalTime -= 1.0f;
        m_frameCount = 0;
    }
}