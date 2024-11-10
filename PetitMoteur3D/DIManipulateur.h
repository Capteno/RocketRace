#pragma once
//#include <dinput.h>
using namespace DirectX;


class DIManipulateur
{
	IDirectInput8* pDirectInput;
	IDirectInputDevice8* pClavier;
	IDirectInputDevice8* pSouris;
	IDirectInputDevice8* pJoystick;
	static bool bDejaInit;
	char tamponClavier[256];
	char ancienTamponClavier[256];

public:
	DIManipulateur();
	bool Init(HINSTANCE hInstance, HWND hWnd);
	~DIManipulateur();

	void StatutClavier() noexcept;
	void SaisirEtatSouris() noexcept;
	bool ToucheAppuyee(UINT touche) noexcept;
	bool ToucheRelachee(UINT touche) noexcept;
	const DIMOUSESTATE& EtatSouris() { return mouseState; }

	void Acquire() noexcept;

protected:
	DIMOUSESTATE mouseState;
};