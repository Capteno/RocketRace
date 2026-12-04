#pragma once
//#include <dinput.h>
#include "Utils/DXCreate.h"

namespace PM3D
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
		void StatutClavier() noexcept;
		void SaisirEtatSouris() noexcept;
		bool ToucheAppuyee(UINT touche) noexcept;
		bool ToucheRelachee(UINT touche) noexcept;
		const DIMOUSESTATE& EtatSouris() noexcept { return mouseState; }
		const DIMOUSESTATE& AncienEtatSouris() noexcept { return previousMouseState; }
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
		ComPtr<IDirectInputDevice8> pClavier;
		ComPtr<IDirectInputDevice8> pSouris;
		ComPtr<IDirectInputDevice8> pJoystick;
		char tamponClavier[256] = "";
		char ancienTamponClavier[256] = "";
	};
} // namespace PM3D
