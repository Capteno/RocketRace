#include "stdafx.h"
#include "Input/InputManager.h"

#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

#include <cstring>

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	bool InputManager::Init(HINSTANCE hInstance, HWND hWnd)
	{
		// Un seul objet DirectInput est permis
		if (!directInput)
		{
			directInput = DXCreate::DirectInput(hInstance);

			// ===== Clavier =====
			keyboard = DXCreate::DirectInputDevice(directInput.Get(), GUID_SysKeyboard);
			ThrowIfFailed(keyboard->SetDataFormat(&c_dfDIKeyboard));
			keyboard->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
			keyboard->Acquire();

			// ===== Souris =====
			mouse = DXCreate::DirectInputDevice(directInput.Get(), GUID_SysMouse);
			ThrowIfFailed(mouse->SetDataFormat(&c_dfDIMouse));
			mouse->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
			mouse->Acquire();
		}

		ReadKeyboardState();
		ReadMouseState();

		return true;
	}

	InputManager::~InputManager()
	{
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

	void InputManager::Acquire() noexcept
	{
		keyboard->Acquire();
		mouse->Acquire();
	}

	// ==================================================================================================================================================== //
	// ============================================================ LECTURE DES PÉRIPHÉRIQUES ============================================================= //
	// ==================================================================================================================================================== //

	void InputManager::ReadKeyboardState() noexcept
	{
		memcpy(previousKeyboardBuffer, keyboardBuffer, sizeof(keyboardBuffer));

		// Clavier perdu (Alt+Tab en DISCL_FOREGROUND) : sans remise à zéro, les touches garderaient leur dernier état
		if (FAILED(keyboard->GetDeviceState(sizeof(keyboardBuffer), &keyboardBuffer))) {
			std::memset(keyboardBuffer, 0, sizeof(keyboardBuffer));
			keyboard->Acquire();
		}
	}

	void InputManager::ReadMouseState() noexcept
	{
		HWND hWnd = GetActiveWindow();

		previousMouseState = mouseState;
		if (FAILED(mouse->GetDeviceState(sizeof(mouseState), &mouseState))) {
			mouseState = {};
			mouse->Acquire();
		}

		POINT cursorPos;
		if (GetCursorPos(&cursorPos))
		{
			if (ScreenToClient(hWnd, &cursorPos))
			{
				mouseX = cursorPos.x;
				mouseY = cursorPos.y;
			}
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CLAVIER ====================================================================== //
	// ==================================================================================================================================================== //

	bool InputManager::IsKeyPressed(UINT key) noexcept
	{
		return (keyboardBuffer[key] & 0x80);
	}

	bool InputManager::IsKeyReleased(UINT key) noexcept
	{
		return (previousKeyboardBuffer[key] & 0x80) && !(keyboardBuffer[key] & 0x80);
	}
} // namespace RocketRace
