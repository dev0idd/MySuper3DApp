#pragma once

#include <windows.h>
#include <windef.h>
#include <unordered_set>
#include "Keys.h"

class Game;

struct MouseMoveEventArgs
{
    float PositionX;
    float PositionY;
    float OffsetX;
    float OffsetY;
    int WheelDelta;
};

class InputDevice
{
    friend class Game;

    Game* game;
    std::unordered_set<Keys>* keys;

public:
    InputDevice(Game* inGame);
    ~InputDevice();

    void AddPressedKey(Keys key);
    void RemovePressedKey(Keys key);
    bool IsKeyDown(Keys key);

    float GetMouseX() const { return m_mouseX; }
    float GetMouseY() const { return m_mouseY; }

protected:
    struct KeyboardInputEventArgs {
        USHORT MakeCode;
        USHORT Flags;
        USHORT VKey;
        UINT   Message;
    };

    enum class MouseButtonFlags
    {
        LeftButtonDown = 1,
        LeftButtonUp = 2,
        RightButtonDown = 4,
        RightButtonUp = 8,
        MiddleButtonDown = 16,
        MiddleButtonUp = 32,
        MouseWheel = 1024,
        None = 0,
    };

    struct RawMouseEventArgs
    {
        int Mode;
        int ButtonFlags;
        int ExtraInformation;
        int Buttons;
        int WheelDelta;
        int X;
        int Y;
    };

    void OnKeyDown(KeyboardInputEventArgs args);
    void OnMouseMove(RawMouseEventArgs args);

private:
    float m_mouseX;
    float m_mouseY;
};