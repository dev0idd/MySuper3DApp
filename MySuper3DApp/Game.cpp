#include "Game.h"
#include <string>
#include <sstream>
#include <iomanip>

Game::Game() : m_input(this), m_leftScore(0), m_rightScore(0),
m_totalTime(0.0f), m_frameCount(0), m_isRunning(true),
m_screenWidth(800), m_screenHeight(800)
{
    m_prevTime = std::chrono::steady_clock::now();
}

Game::~Game()
{
    Shutdown();
}

bool Game::Initialize(HINSTANCE hInstance)
{
    if (!m_window.Initialize(hInstance, (int)m_screenWidth, (int)m_screenHeight, L"Pong Game"))
        return false;

    if (!m_renderer.Initialize(m_window.GetHandle(), (int)m_screenWidth, (int)m_screenHeight))
        return false;

    float paddleWidth = 20;
    float paddleHeight = 120;
    m_leftPaddle.Initialize(30, m_screenHeight / 2, paddleWidth, paddleHeight, m_screenHeight);
    m_rightPaddle.Initialize(m_screenWidth - 30, m_screenHeight / 2, paddleWidth, paddleHeight, m_screenHeight);

    m_ball.Initialize(m_screenWidth, m_screenHeight);

    m_obstacleBall.Initialize(m_screenWidth / 2, m_screenHeight / 2, 140.0f, 40.0f, 3.0f);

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

        if (deltaTime > 0.033f) deltaTime = 0.033f;

        UpdateGame(deltaTime);

        m_renderer.Update(deltaTime);
        m_renderer.BeginFrame();

        m_renderer.ClearScreen(0.0f, 0.0f, 0.0f, 1.0f);

        m_renderer.DrawDashedLine(m_screenWidth / 2, 0, m_screenWidth / 2, m_screenHeight, 1.0f, 1.0f, 1.0f, 1.0f);

        float leftPaddleX = m_leftPaddle.GetPosition().x - m_leftPaddle.GetWidth() / 2;
        float leftPaddleY = m_leftPaddle.GetPosition().y - m_leftPaddle.GetHeight() / 2;
        m_renderer.DrawRectangle(leftPaddleX, leftPaddleY, m_leftPaddle.GetWidth(), m_leftPaddle.GetHeight(), 1.0f, 1.0f, 1.0f, 1.0f);

        float rightPaddleX = m_rightPaddle.GetPosition().x - m_rightPaddle.GetWidth() / 2;
        float rightPaddleY = m_rightPaddle.GetPosition().y - m_rightPaddle.GetHeight() / 2;
        m_renderer.DrawRectangle(rightPaddleX, rightPaddleY, m_rightPaddle.GetWidth(), m_rightPaddle.GetHeight(), 1.0f, 1.0f, 1.0f, 1.0f);

        float ballX = m_ball.GetPosition().x - m_ball.GetRadius();
        float ballY = m_ball.GetPosition().y - m_ball.GetRadius();
        float ballSize = m_ball.GetRadius() * 2;
        m_renderer.DrawRectangle(ballX, ballY, ballSize, ballSize, 1.0f, 1.0f, 1.0f, 1.0f);

        float obstacleX = m_obstacleBall.GetPosition().x - m_obstacleBall.GetRadius();
        float obstacleY = m_obstacleBall.GetPosition().y - m_obstacleBall.GetRadius();
        float obstacleSize = m_obstacleBall.GetRadius() * 2;
        m_renderer.DrawRectangle(obstacleX, obstacleY, obstacleSize, obstacleSize, 1.0f, 0.0f, 0.0f, 1.0f);

        m_renderer.EndFrame();

        CalculateFrameStats();
    }
}

void Game::UpdateGame(float deltaTime)
{
    float moveDirection = 0;
    if (GetAsyncKeyState('W') & 0x8000)
        moveDirection = -1;
    else if (GetAsyncKeyState('S') & 0x8000)
        moveDirection = 1;

    m_leftPaddle.Update(deltaTime, moveDirection);

    float aiMove = 0;
    float ballY = m_ball.GetPosition().y;
    float paddleY = m_rightPaddle.GetPosition().y;
    float paddleHeight = m_rightPaddle.GetHeight();

    if (ballY < paddleY - paddleHeight / 4)
        aiMove = -0.8f;
    else if (ballY > paddleY + paddleHeight / 4)
        aiMove = 0.8f;

    m_rightPaddle.Update(deltaTime, aiMove);

    m_obstacleBall.Update(deltaTime);

    m_ball.Update(deltaTime);

    CheckCollisions();

    m_ball.CheckCollisionWithObstacle(m_obstacleBall.GetPosition(), m_obstacleBall.GetRadius());
}

void Game::CheckCollisions()
{
    DirectX::XMFLOAT2 ballPos = m_ball.GetPosition();
    float ballRadius = m_ball.GetRadius();
    DirectX::XMFLOAT2 leftPaddlePos = m_leftPaddle.GetPosition();
    float leftPaddleWidth = m_leftPaddle.GetWidth();
    float leftPaddleHeight = m_leftPaddle.GetHeight();

    float closestX = max(leftPaddlePos.x - leftPaddleWidth / 2, min(ballPos.x, leftPaddlePos.x + leftPaddleWidth / 2));
    float closestY = max(leftPaddlePos.y - leftPaddleHeight / 2, min(ballPos.y, leftPaddlePos.y + leftPaddleHeight / 2));

    float dx = closestX - ballPos.x;
    float dy = closestY - ballPos.y;
    float distance = sqrt(dx * dx + dy * dy);

    if (distance < ballRadius)
    {
        float hitPos = (ballPos.y - leftPaddlePos.y) / leftPaddleHeight;
        float angle = (hitPos - 0.5f) * 1.5f;

        DirectX::XMFLOAT2 velocity = m_ball.GetVelocity();
        float speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y);

        speed *= 1.05f;
        if (speed > 800) speed = 800;

        m_ball.SetVelocity(speed * cos(angle), speed * sin(angle));

        if (m_ball.GetVelocity().x < 0)
            m_ball.SetVelocity(-m_ball.GetVelocity().x, m_ball.GetVelocity().y);

        m_ball.SetPosition(leftPaddlePos.x + leftPaddleWidth / 2 + ballRadius, ballPos.y);
    }

    DirectX::XMFLOAT2 rightPaddlePos = m_rightPaddle.GetPosition();
    float rightPaddleWidth = m_rightPaddle.GetWidth();
    float rightPaddleHeight = m_rightPaddle.GetHeight();

    closestX = max(rightPaddlePos.x - rightPaddleWidth / 2, min(ballPos.x, rightPaddlePos.x + rightPaddleWidth / 2));
    closestY = max(rightPaddlePos.y - rightPaddleHeight / 2, min(ballPos.y, rightPaddlePos.y + rightPaddleHeight / 2));

    dx = closestX - ballPos.x;
    dy = closestY - ballPos.y;
    distance = sqrt(dx * dx + dy * dy);

    if (distance < ballRadius)
    {
        float hitPos = (ballPos.y - rightPaddlePos.y) / rightPaddleHeight;
        float angle = (hitPos - 0.5f) * 1.5f;

        DirectX::XMFLOAT2 velocity = m_ball.GetVelocity();
        float speed = sqrt(velocity.x * velocity.x + velocity.y * velocity.y);

        speed *= 1.05f;
        if (speed > 800) speed = 800;

        m_ball.SetVelocity(-speed * cos(angle), speed * sin(angle));

        if (m_ball.GetVelocity().x > 0)
            m_ball.SetVelocity(-m_ball.GetVelocity().x, m_ball.GetVelocity().y);

        m_ball.SetPosition(rightPaddlePos.x - rightPaddleWidth / 2 - ballRadius, ballPos.y);
    }

    if (ballPos.x - ballRadius <= 0)
    {
        m_rightScore++;
        UpdateScore();
        m_ball.Reset();
    }
    else if (ballPos.x + ballRadius >= m_screenWidth)
    {
        m_leftScore++;
        UpdateScore();
        m_ball.Reset();
    }
}

void Game::UpdateScore()
{
    std::wstringstream wss;
    wss << L"PONG  |  "
        << std::setw(2) << std::setfill(L'0') << m_leftScore
        << L"  :  "
        << std::setw(2) << std::setfill(L'0') << m_rightScore;
    SetWindowText(m_window.GetHandle(), wss.str().c_str());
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
        m_totalTime -= 1.0f;
        m_frameCount = 0;
    }
}