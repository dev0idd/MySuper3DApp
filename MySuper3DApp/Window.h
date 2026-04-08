#pragma once
#include <windows.h>

class Window
{
public:
    Window();
    ~Window();

    bool Initialize(HINSTANCE hInstance, int width, int height, LPCWSTR title);
    void Shutdown();
    void ProcessMessages();
    bool IsRunning() const { return m_isRunning; }
    HWND GetHandle() const { return m_hWnd; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND m_hWnd;
    HINSTANCE m_hInstance;
    int m_width;
    int m_height;
    bool m_isRunning;
    LPCWSTR m_title;
};
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_KEYDOWN:
        if (static_cast<unsigned int>(wParam) == 27)
            PostQuitMessage(0);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}