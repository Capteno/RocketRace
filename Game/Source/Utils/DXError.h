#pragma once

#include <source_location>

namespace RocketRace
{
	// Exception lancée quand un appel DirectX / COM échoue (ThrowIfFailed, DXCreate).
	// Attrapée dans _tWinMain, qui affiche le message du code, le HRESULT et l'endroit de l'appel.
	struct DXError
	{
		HRESULT hr;						// raison donnée par DirectX (ex. 0x80070057 = E_INVALIDARG)
		int code;						// code de Ressource/resource.h (DXE_...), 0 si aucun
		std::source_location location;	// fichier, ligne et fonction de l'appel qui a échoué
	};

	// Lance DXError si l'appel DirectX / COM a échoué (location = endroit de l'appel, rempli automatiquement).
	// Pour les appels qui ne créent rien (ResizeBuffers, SetDataFormat...) ; les créations passent par Utils/DXCreate.h.
	inline void ThrowIfFailed(HRESULT hr, int code = 0, std::source_location location = std::source_location::current())
	{
		if (FAILED(hr))
		{
			throw DXError{ hr, code, location };
		}
	}
} // namespace RocketRace
