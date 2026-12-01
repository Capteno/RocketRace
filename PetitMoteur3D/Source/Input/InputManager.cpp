#include "stdafx.h"
#include "Input/InputManager.h"
#include "Utils/util.h" 
#include "Ressource/resource.h" 
bool InputManager::bDejaInit = false;
InputManager* InputManager::singleton = nullptr;

InputManager::InputManager() noexcept {
	pDirectInput = nullptr;
	pClavier = nullptr;
	pSouris = nullptr;
	pJoystick = nullptr;
}

InputManager::~InputManager() {
	if (pClavier)
	{
		pClavier->Unacquire();
		pClavier->Release();
		pClavier = nullptr;
	}
	if (pSouris)
	{
		pSouris->Unacquire();
		pSouris->Release();
		pSouris = nullptr;
	}
	if (pJoystick)
	{
		pJoystick->Unacquire();
		pJoystick->Release();
		pJoystick = nullptr;
	}
	if (pDirectInput)
	{
		pDirectInput->Release();
		pClavier = nullptr;
	}
}

bool InputManager::Init(HINSTANCE hInstance, HWND hWnd)
{
	// Un seul objet DirectInput est permis 
	if (!bDejaInit)
	{
		// Objet DirectInput 
		DXEssayer(DirectInput8Create(hInstance,
			DIRECTINPUT_VERSION,
			IID_IDirectInput8,
			(void**)&pDirectInput,
			NULL), ERREUR_CREATION_DIRECTINPUT); //ERREUR_CREATION_DIRECTINPUT
		// Objet Clavier 
		DXEssayer(pDirectInput->CreateDevice(GUID_SysKeyboard,
			&pClavier,
			NULL),
			ERREUR_CREATION_CLAVIER); //ERREUR_CREATION_CLAVIER
		DXEssayer(pClavier->SetDataFormat(&c_dfDIKeyboard),
			ERREUR_CREATION_FORMAT_CLAVIER);//ERREUR_CREATION_FORMAT_CLAVIER

		pClavier->SetCooperativeLevel(hWnd,
			DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

		pClavier->Acquire();
		// Objet Souris 
		DXEssayer(pDirectInput->CreateDevice(GUID_SysMouse, &pSouris, NULL),
			0);
		DXEssayer(pSouris->SetDataFormat(&c_dfDIMouse), 0);

		pSouris->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

		pSouris->Acquire();
		// Objet Joystick 
		bDejaInit = true;
	}

	StatutClavier();
	SaisirEtatSouris();

	return true;
}

void InputManager::StatutClavier() noexcept
{
	// Save current state to previous state
	memcpy(ancienTamponClavier, tamponClavier, sizeof(tamponClavier));

	// Get the new state
	pClavier->GetDeviceState(sizeof(tamponClavier), (void*)&tamponClavier);
}

bool InputManager::ToucheAppuyee(UINT touche) noexcept
{
	return (tamponClavier[touche] & 0x80);
}

bool InputManager::ToucheRelachee(UINT touche) noexcept
{
	return (ancienTamponClavier[touche] & 0x80) && !(tamponClavier[touche] & 0x80);
}

void InputManager::SaisirEtatSouris() noexcept
{
	HWND hWnd = GetActiveWindow();
	RECT rect;
	previousMouseState = mouseState;
	pSouris->GetDeviceState(sizeof(mouseState), (void*)&mouseState);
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
	pClavier->Acquire();
	pSouris->Acquire();
}