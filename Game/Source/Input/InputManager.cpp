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
		if (!pDirectInput)
		{
			// Objet DirectInput 
			pDirectInput = DXCreate::DirectInput(hInstance, DIRECTINPUT_CREATION_ERROR);
			// Objet Clavier 
			pKeyboard = DXCreate::DirectInputDevice(pDirectInput.Get(), GUID_SysKeyboard, KEYBOARD_CREATION_ERROR);
			ThrowIfFailed(pKeyboard->SetDataFormat(&c_dfDIKeyboard), KEYBOARD_FORMAT_CREATION_ERROR);

			pKeyboard->SetCooperativeLevel(hWnd,
				DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			pKeyboard->Acquire();
			// Objet Souris 
			pMouse = DXCreate::DirectInputDevice(pDirectInput.Get(), GUID_SysMouse, 0);
			ThrowIfFailed(pMouse->SetDataFormat(&c_dfDIMouse));

			pMouse->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			pMouse->Acquire();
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
		pKeyboard->GetDeviceState(sizeof(keyboardBuffer), &keyboardBuffer);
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
		pMouse->GetDeviceState(sizeof(mouseState), &mouseState);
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
		pKeyboard->Acquire();
		pMouse->Acquire();
	}

	InputManager::~InputManager() {
		if (pKeyboard)
		{
			pKeyboard->Unacquire();
		}
		if (pMouse)
		{
			pMouse->Unacquire();
		}
		if (pJoystick)
		{
			pJoystick->Unacquire();
		}
	}
} // namespace RocketRace
