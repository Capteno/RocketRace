#pragma once

namespace RocketRace
{

	enum class DeviceInfoType
	{
		CurrentAdapter
	};

	class DeviceInfo
	{
	public:

		DeviceInfo(int adapterIndex);

		DeviceInfo(DXGI_MODE_DESC modeDesc);

		bool IsValid() const noexcept { return isValid; }
		int GetWidth() const noexcept { return width; }
		int GetHeight() const noexcept { return height; }
		int GetMemory() const noexcept { return memory; }
		const wchar_t* GetMapName() const noexcept { return mapName; }
		void GetDesc(DXGI_MODE_DESC& modeDesc) noexcept { modeDesc = mode; }

	private:
		bool isValid = false;
		int width = 0;
		int height = 0;
		int memory = 0;
		wchar_t mapName[100]{};

		DXGI_MODE_DESC mode{};

	};
}
