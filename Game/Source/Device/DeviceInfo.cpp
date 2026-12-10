#include "stdafx.h"
#include "Device/DeviceInfo.h"

#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

#include <dxgi.h>

#include <vector>

namespace RocketRace
{
	// Pour obtenir les informations à partir d’un numéro d’adaptateur
	// 0 = courant = DeviceInfoType::CurrentAdapter
	DeviceInfo::DeviceInfo(int adapterIndex)
	{
		const ComPtr<IDXGIFactory> factory = DXCreate::DXGIFactory(0);
		ComPtr<IDXGIAdapter> adapter;
		ComPtr<IDXGIOutput> output;
		isValid = false;

		if (FAILED(factory->EnumAdapters(adapterIndex, adapter.GetAddressOf()))) return;
		// Obtenir les informations de la première sortie de l’adaptateur
		// (Le moniteur)
		if (FAILED(adapter->EnumOutputs(0, output.GetAddressOf()))) return;
		// Obtenir la description de l’état courant
		DXGI_OUTPUT_DESC outDesc;
		output->GetDesc(&outDesc);
		width = outDesc.DesktopCoordinates.right - outDesc.DesktopCoordinates.left;
		height = outDesc.DesktopCoordinates.bottom - outDesc.DesktopCoordinates.top;
		isValid = true;

		DXGI_ADAPTER_DESC desc;
		adapter->GetDesc(&desc);
		// Mémoire dédiée (en megabytes).
		memory = static_cast<int>(desc.DedicatedVideoMemory / 1024 / 1024);
		// Nom de la carte video.
		wcscpy_s(mapName, 100, desc.Description);
	}

	DeviceInfo::DeviceInfo(DXGI_MODE_DESC modeDesc)
	{
		// Énumération des adaptateurs
		const ComPtr<IDXGIFactory> factory = DXCreate::DXGIFactory(0);
		ComPtr<IDXGIAdapter> adapter;
		std::vector<ComPtr<IDXGIAdapter>> adapters;
		for (UINT i = 0;
			factory->EnumAdapters(i, adapter.ReleaseAndGetAddressOf()) != DXGI_ERROR_NOT_FOUND; ++i)
		{
			adapters.push_back(adapter);
		}
		// On travaille presque toujours avec adapters[0]
		// à moins d’avoir plusieurs cartes non-hybrides
		*this = DeviceInfo(0);
		// Obtenir la sortie 0 - le moniteur principal
		const ComPtr<IDXGIOutput> output = DXCreate::Output(adapters[0].Get(), 0, 0);

		// Obtenir le mode le plus intéressant
		ThrowIfFailed(output->FindClosestMatchingMode(&modeDesc, &mode, nullptr));
	}
}