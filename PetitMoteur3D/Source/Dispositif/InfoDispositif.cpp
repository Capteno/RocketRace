#include "stdafx.h"
#include "Dispositif/InfoDispositif.h"

#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

#include <dxgi.h>

#include <vector>

namespace PM3D
{
	// Pour obtenir les informations à partir d’un numéro d’adaptateur
	// 0 = courant = ADAPTATEUR_COURANT
	InfoDispositif::InfoDispositif(int NoAdaptateur)
	{
		const ComPtr<IDXGIFactory> pFactory = DXCreate::DXGIFactory(0);
		ComPtr<IDXGIAdapter> pAdapter;
		ComPtr<IDXGIOutput> pOutput;
		valide = false;

		if (FAILED(pFactory->EnumAdapters(NoAdaptateur, pAdapter.GetAddressOf()))) return;
		// Obtenir les informations de la première sortie de l’adaptateur
		// (Le moniteur)
		if (FAILED(pAdapter->EnumOutputs(0, pOutput.GetAddressOf()))) return;
		// Obtenir la description de l’état courant
		DXGI_OUTPUT_DESC outDesc;
		pOutput->GetDesc(&outDesc);
		largeur = outDesc.DesktopCoordinates.right - outDesc.DesktopCoordinates.left;
		hauteur = outDesc.DesktopCoordinates.bottom - outDesc.DesktopCoordinates.top;
		valide = true;

		DXGI_ADAPTER_DESC Desc;
		pAdapter->GetDesc(&Desc);
		// Mémoire dédiée (en megabytes).
		memoire = static_cast<int>(Desc.DedicatedVideoMemory / 1024 / 1024);
		// Nom de la carte video.
		wcscpy_s(nomcarte, 100, Desc.Description);
	}

	InfoDispositif::InfoDispositif(DXGI_MODE_DESC modeDesc)
	{
		// Énumération des adaptateurs
		const ComPtr<IDXGIFactory> pFactory = DXCreate::DXGIFactory(0);
		ComPtr<IDXGIAdapter> pAdapter;
		std::vector<ComPtr<IDXGIAdapter>> vAdapters;
		for (UINT i = 0;
			pFactory->EnumAdapters(i, pAdapter.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; ++i)
		{
			vAdapters.push_back(pAdapter);
		}
		// On travaille presque toujours avec vAdapters[0]
		// à moins d’avoir plusieurs cartes non-hybrides
		*this = InfoDispositif(0);
		// Obtenir la sortie 0 - le moniteur principal
		const ComPtr<IDXGIOutput> pOutput = DXCreate::Output(vAdapters[0].Get(), 0, 0);

		// Obtenir le mode le plus intéressant
		ThrowIfFailed(pOutput->FindClosestMatchingMode(&modeDesc, &mode, nullptr));
	}
}