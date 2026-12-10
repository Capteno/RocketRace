#include "stdafx.h"
#include "Input/InputManager.h"

#include "Resources/resource.h"
#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

#include <cstring>

namespace RocketRace
{
	bool InputManager::Init(HINSTANCE hInstance, HWND hWnd)
	{
		// Un seul objet DirectInput est permis 
		if (!directInput)
		{
			// Objet DirectInput 
			directInput = DXCreate::DirectInput(hInstance, DIRECTINPUT_CREATION_ERROR);
			// Objet Clavier 
			keyboard = DXCreate::DirectInputDevice(directInput.Get(), GUID_SysKeyboard, KEYBOARD_CREATION_ERROR);
			ThrowIfFailed(keyboard->SetDataFormat(&c_dfDIKeyboard), KEYBOARD_FORMAT_CREATION_ERROR);

			keyboard->SetCooperativeLevel(hWnd,
				DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			keyboard->Acquire();
			// Objet Souris 
			mouse = DXCreate::DirectInputDevice(directInput.Get(), GUID_SysMouse, 0);
			ThrowIfFailed(mouse->SetDataFormat(&c_dfDIMouse));

			mouse->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			mouse->Acquire();
			// Objet Joystick 
		}

		ReadKeyboardState();
		ReadMouseState();

		return true;
	}

	void InputManager::ReadKeyboardState() noexcept
	{
		// Save current state to previous state
		memcpy(previousKeyboardBuffer, keyboardBuffer, sizeof(keyboardBuffer));

		// Get the new state
		keyboard->GetDeviceState(sizeof(keyboardBuffer), &keyboardBuffer);
	}

	bool InputManager::IsKeyPressed(UINT key) noexcept
	{
		return (keyboardBuffer[key] & 0x80);
	}

	bool InputManager::IsKeyReleased(UINT key) noexcept
	{
		return (previousKeyboardBuffer[key] & 0x80) && !(keyboardBuffer[key] & 0x80);
	}

	void InputManager::ReadMouseState() noexcept
	{
		HWND hWnd = GetActiveWindow();
		RECT rect;
		previousMouseState = mouseState;
		mouse->GetDeviceState(sizeof(mouseState), &mouseState);
		POINT cursorPos;
		if (GetCursorPos(&cursorPos))
		{
			if (ScreenToClient(hWnd, &cursorPos))
			{
				if (GetWindowRect(hWnd, &rect)) {
					mouseX = cursorPos.x;
					mouseY = cursorPos.y;
				}
			}
		}
	}

	void InputManager::Acquire() noexcept
	{
		keyboard->Acquire();
		mouse->Acquire();
	}

	InputManager::~InputManager() {
		if (keyboard)
		{
			keyboard->Unacquire();
		}
		if (mouse)
		{
			mouse->Unacquire();
		}
		if (joystick)
		{
			joystick->Unacquire();
		}
	}
} // namespace RocketRace
