#include "stdafx.h"
#include "Input/InputManager.h"

#include "Ressource/resource.h"
#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

#include <cstring>

namespace PM3D
{
	bool InputManager::Init(HINSTANCE hInstance, HWND hWnd)
	{
		// Un seul objet DirectInput est permis 
		if (!pDirectInput)
		{
			// Objet DirectInput 
			pDirectInput = DXCreate::DirectInput(hInstance, ERREUR_CREATION_DIRECTINPUT);
			// Objet Clavier 
			pClavier = DXCreate::DirectInputDevice(pDirectInput.Get(), GUID_SysKeyboard, ERREUR_CREATION_CLAVIER);
			ThrowIfFailed(pClavier->SetDataFormat(&c_dfDIKeyboard), ERREUR_CREATION_FORMAT_CLAVIER);

			pClavier->SetCooperativeLevel(hWnd,
				DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			pClavier->Acquire();
			// Objet Souris 
			pSouris = DXCreate::DirectInputDevice(pDirectInput.Get(), GUID_SysMouse, 0);
			ThrowIfFailed(pSouris->SetDataFormat(&c_dfDIMouse));

			pSouris->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

			pSouris->Acquire();
			// Objet Joystick 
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
		pClavier->GetDeviceState(sizeof(tamponClavier), &tamponClavier);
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
		pSouris->GetDeviceState(sizeof(mouseState), &mouseState);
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

	InputManager::~InputManager() {
		if (pClavier)
		{
			pClavier->Unacquire();
		}
		if (pSouris)
		{
			pSouris->Unacquire();
		}
		if (pJoystick)
		{
			pJoystick->Unacquire();
		}
	}
} // namespace PM3D
