#pragma once
//#include <dinput.h>
#include "Utils/DXCreate.h"

namespace RocketRace
{
	class InputManager
	{
	public:
		int mouseX;
		int mouseY;

		bool Init(HINSTANCE hInstance, HWND hWnd);

		// Accès à l'instance Singleton
		static InputManager& GetInstance() noexcept {
			static InputManager singleton;
			return singleton;
		}
		void ReadKeyboardState() noexcept;
		void ReadMouseState() noexcept;
		bool IsKeyPressed(UINT key) noexcept;
		bool IsKeyReleased(UINT key) noexcept;
		const DIMOUSESTATE& MouseState() noexcept { return mouseState; }
		const DIMOUSESTATE& PreviousMouseState() noexcept { return previousMouseState; }
		bool is_leftbutton_pressed() const noexcept { if (mouseState.rgbButtons[0]) return true;   return false; }
		bool is_rightbutton_pressed() const noexcept { if (mouseState.rgbButtons[1]) return true;   return false; }
		bool is_middlebutton_pressed() const noexcept { if (mouseState.rgbButtons[2]) return true;   return false; }
		bool is_leftbutton_released() const noexcept { if (!mouseState.rgbButtons[0] && previousMouseState.rgbButtons[0]) return true;   return false; }
		bool is_rightbutton_released() const noexcept { if (!mouseState.rgbButtons[1] && previousMouseState.rgbButtons[1]) return true;   return false; }
		bool is_middlebutton_released() const noexcept { if (!mouseState.rgbButtons[2] && previousMouseState.rgbButtons[2]) return true;   return false; }
		void Acquire() noexcept;

	protected:
		DIMOUSESTATE mouseState;
		DIMOUSESTATE previousMouseState;

	private:
		InputManager() noexcept = default;
		~InputManager();
		InputManager(const InputManager&) = delete;
		InputManager& operator=(const InputManager&) = delete;

		ComPtr<IDirectInput8> pDirectInput;
		ComPtr<IDirectInputDevice8> pKeyboard;
		ComPtr<IDirectInputDevice8> pMouse;
		ComPtr<IDirectInputDevice8> pJoystick;
		char keyboardBuffer[256] = "";
		char previousKeyboardBuffer[256] = "";
	};
} // namespace RocketRace
