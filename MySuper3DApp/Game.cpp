#include "Game.h"
#include "GameObject.h"
#include "Mesh.h"
#include <windows.h>

Game::Game() : m_totalTime(0.0f), m_frameCount(0), m_isRunning(true),
m_screenWidth(1280), m_screenHeight(720)
{
    m_prevTime = std::chrono::steady_clock::now();
}

Game::~Game()
{
    Shutdown();
}

bool Game::Initialize(HINSTANCE hInstance)
{
    if (!m_window.Initialize(hInstance, (int)m_screenWidth, (int)m_screenHeight, L"Solar System 3D"))
        return false;

    if (!m_renderer.Initialize(m_window.GetHandle(), (int)m_screenWidth, (int)m_screenHeight))
        return false;

    m_camera.Initialize(m_screenWidth / m_screenHeight);
    m_renderer.SetCamera(&m_camera);

    CreateSolarSystem();

    return true;
}

void Game::CreateSolarSystem()
{
    ID3D11Device* device = m_renderer.GetDevice();

    Mesh* sunMesh = new Mesh();
    sunMesh->CreateSphere(device, 1.5f, XMFLOAT4(1.0f, 0.8f, 0.2f, 1.0f));
    m_meshes.push_back(sunMesh);

    Mesh* bluePlanetMesh = new Mesh();
    bluePlanetMesh->CreateSphere(device, 0.5f, XMFLOAT4(0.3f, 0.6f, 1.0f, 1.0f));
    m_meshes.push_back(bluePlanetMesh);

    Mesh* redPlanetMesh = new Mesh();
    redPlanetMesh->CreateSphere(device, 0.45f, XMFLOAT4(0.9f, 0.3f, 0.2f, 1.0f));
    m_meshes.push_back(redPlanetMesh);

    Mesh* moonMesh = new Mesh();
    moonMesh->CreateSphere(device, 0.2f, XMFLOAT4(0.8f, 0.8f, 0.9f, 1.0f));
    m_meshes.push_back(moonMesh);

    Mesh* gasGiantMesh = new Mesh();
    gasGiantMesh->CreateSphere(device, 0.9f, XMFLOAT4(0.7f, 0.6f, 0.4f, 1.0f));
    m_meshes.push_back(gasGiantMesh);

    GameObject* sun = new GameObject();
    sun->Initialize(1.5f, 0, 0, 0.3f, XMFLOAT4(1.0f, 0.8f, 0.2f, 1.0f));
    m_objects.push_back(sun);

    GameObject* mercury = new GameObject();
    mercury->Initialize(0.35f, 3.5f, 1.5f, 0.8f, XMFLOAT4(0.7f, 0.5f, 0.3f, 1.0f));
    mercury->SetParent(sun);
    m_objects.push_back(mercury);

    GameObject* venus = new GameObject();
    venus->Initialize(0.45f, 5.0f, 1.0f, 0.6f, XMFLOAT4(1.0f, 0.7f, 0.4f, 1.0f));
    venus->SetParent(sun);
    m_objects.push_back(venus);

    GameObject* earth = new GameObject();
    earth->Initialize(0.5f, 6.5f, 0.8f, 1.0f, XMFLOAT4(0.2f, 0.5f, 0.9f, 1.0f));
    earth->SetParent(sun);
    m_objects.push_back(earth);

    GameObject* moon = new GameObject();
    moon->Initialize(0.18f, 1.2f, 3.5f, 1.5f, XMFLOAT4(0.8f, 0.8f, 0.9f, 1.0f));
    moon->SetParent(earth);
    m_objects.push_back(moon);

    GameObject* mars = new GameObject();
    mars->Initialize(0.4f, 8.0f, 0.6f, 0.7f, XMFLOAT4(0.9f, 0.3f, 0.2f, 1.0f));
    mars->SetParent(sun);
    m_objects.push_back(mars);

    GameObject* jupiter = new GameObject();
    jupiter->Initialize(0.9f, 10.5f, 0.4f, 0.5f, XMFLOAT4(0.7f, 0.6f, 0.4f, 1.0f));
    jupiter->SetParent(sun);
    m_objects.push_back(jupiter);

    GameObject* io = new GameObject();
    io->Initialize(0.2f, 1.4f, 2.8f, 1.2f, XMFLOAT4(0.6f, 0.6f, 0.6f, 1.0f));
    io->SetParent(jupiter);
    m_objects.push_back(io);

    GameObject* europa = new GameObject();
    europa->Initialize(0.18f, 1.9f, 2.2f, 1.0f, XMFLOAT4(0.5f, 0.5f, 0.7f, 1.0f));
    europa->SetParent(jupiter);
    m_objects.push_back(europa);

    GameObject* saturn = new GameObject();
    saturn->Initialize(0.8f, 12.5f, 0.3f, 0.6f, XMFLOAT4(0.8f, 0.7f, 0.5f, 1.0f));
    saturn->SetParent(sun);
    m_objects.push_back(saturn);
}

void Game::Update(float deltaTime)
{
    if (GetAsyncKeyState('P') & 0x8000)
    {
        m_camera.ToggleProjection();
        Sleep(200);
    }

    if (GetAsyncKeyState('C') & 0x8000)
    {
        m_camera.ToggleMode();
        Sleep(200);
    }

    m_camera.Update(m_window.GetHandle(), deltaTime);

    for (auto obj : m_objects)
    {
        obj->Update(deltaTime);
    }
}

void Game::Render()
{
    m_renderer.BeginFrame();
    m_renderer.ClearScreen(0.0f, 0.0f, 0.0f, 1.0f);

    for (size_t i = 0; i < m_objects.size(); i++)
    {
        Mesh* mesh = nullptr;

        float radius = m_objects[i]->GetRadius();
        if (radius > 1.0f) mesh = m_meshes[0];
        else if (radius > 0.7f) mesh = m_meshes[4];
        else if (radius > 0.4f) mesh = m_meshes[1];
        else mesh = m_meshes[3];

        if (mesh)
        {
            m_renderer.SetWorldMatrix(m_objects[i]->GetWorldMatrix());
            m_renderer.DrawMesh(mesh->GetVertexBuffer(), mesh->GetIndexBuffer(), mesh->GetIndexCount());
        }
    }

    m_renderer.EndFrame();
}

void Game::Run()
{
    ShowCursor(false);

    while (m_isRunning)
    {
        m_window.ProcessMessages();
        m_isRunning = m_window.IsRunning();

        if (!m_isRunning) break;

        auto curTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(curTime - m_prevTime).count();
        m_prevTime = curTime;
        if (deltaTime > 0.033f) deltaTime = 0.033f;

        Update(deltaTime);
        Render();
        CalculateFrameStats();
    }

    ShowCursor(true);
}

void Game::Shutdown()
{
    for (auto mesh : m_meshes) delete mesh;
    for (auto obj : m_objects) delete obj;
    m_meshes.clear();
    m_objects.clear();
    m_renderer.Shutdown();
    m_window.Shutdown();
}

void Game::CalculateFrameStats()
{
    auto curTime = std::chrono::steady_clock::now();
    float deltaTime = std::chrono::duration<float>(curTime - m_prevTime).count();

    m_totalTime += deltaTime;
    m_frameCount++;

    if (m_totalTime > 1.0f)
    {
        float fps = m_frameCount / m_totalTime;

        wchar_t text[256];
        swprintf_s(text, L"Solar System 3D - FPS: %.0f", fps);
        SetWindowText(m_window.GetHandle(), text);

        m_totalTime -= 1.0f;
        m_frameCount = 0;
    }
}