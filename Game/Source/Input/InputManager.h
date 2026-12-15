#pragma once
//#include <dinput.h>
#include "Utils/DXCreate.h"
#include "Utils/Singleton.h"

namespace RocketRace
{
	class InputManager : public Singleton<InputManager>
	{
	public:
		// Position du curseur dans la zone client, lue par UIManager
		int mouseX;
		int mouseY;

	private:
		ComPtr<IDirectInput8> directInput;
		ComPtr<IDirectInputDevice8> keyboard;
		ComPtr<IDirectInputDevice8> mouse;
		ComPtr<IDirectInputDevice8> joystick;

		// États courant et précédent, pour détecter les relâchements
		char keyboardBuffer[256] = "";
		char previousKeyboardBuffer[256] = "";
		DIMOUSESTATE mouseState;
		DIMOUSESTATE previousMouseState;

	public:
		// ===== Cycle de vie =====
		bool Init(HINSTANCE hInstance, HWND hWnd);
		~InputManager();
		void Acquire() noexcept;

		// ===== Lecture des périphériques =====
		void ReadKeyboardState() noexcept;
		void ReadMouseState() noexcept;

		// ===== Clavier =====
		bool IsKeyPressed(UINT key) noexcept;
		bool IsKeyReleased(UINT key) noexcept;

		// ===== Souris =====
		const DIMOUSESTATE& MouseState() noexcept { return mouseState; }
		const DIMOUSESTATE& PreviousMouseState() noexcept { return previousMouseState; }

		bool IsLeftButtonPressed() const noexcept
		{
			if (mouseState.rgbButtons[0])
			{
				return true;
			}
			return false;
		}

		bool IsRightButtonPressed() const noexcept
		{
			if (mouseState.rgbButtons[1])
			{
				return true;
			}
			return false;
		}

		bool IsMiddleButtonPressed() const noexcept
		{
			if (mouseState.rgbButtons[2])
			{
				return true;
			}
			return false;
		}

		bool IsLeftButtonReleased() const noexcept
		{
			if (!mouseState.rgbButtons[0] && previousMouseState.rgbButtons[0])
			{
				return true;
			}
			return false;
		}

		bool IsRightButtonReleased() const noexcept
		{
			if (!mouseState.rgbButtons[1] && previousMouseState.rgbButtons[1])
			{
				return true;
			}
			return false;
		}

		bool IsMiddleButtonReleased() const noexcept
		{
			if (!mouseState.rgbButtons[2] && previousMouseState.rgbButtons[2])
			{
				return true;
			}
			return false;
		}
	};
} // namespace RocketRace
