#pragma once
//#include <dinput.h>
using namespace DirectX;


class InputManager
{
	IDirectInput8* pDirectInput;
	IDirectInputDevice8* pClavier;
	IDirectInputDevice8* pSouris;
	IDirectInputDevice8* pJoystick;
	char tamponClavier[256];
	char ancienTamponClavier[256];
	static InputManager* singleton;
public:
	static bool bDejaInit;
	int mouseX;
	int mouseY;
	InputManager() noexcept;
	bool Init(HINSTANCE hInstance, HWND hWnd);
	~InputManager();

	// Accès à l'instance Singleton
	static InputManager* GetInstance() {
		if (!singleton)
			singleton = new InputManager() ;  // Instanciation paresseuse (lors du premier appel)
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
};