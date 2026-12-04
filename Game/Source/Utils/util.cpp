#include "stdafx.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <ShlObj.h>

#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <system_error>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	PxVec3 XMVECTORToPxVec3(XMVECTOR vector)
	{
			return PxVec3(vector.vector4_f32[0], vector.vector4_f32[1], vector.vector4_f32[2]);
	}

	XMVECTOR PxVec3ToXMVECTOR(PxVec3 vector) noexcept
	{
		return XMVectorSet(vector.x, vector.y, vector.z, 0.0f);
	}

	PxVec3 PXtoDX(PxVec3 vector)
	{
		return PxVec3(-vector.x, vector.y, vector.z);
	}

	XMVECTOR PXtoDX(XMVECTOR vector) noexcept
	{
		return XMVectorSet(-vector.vector4_f32[0], vector.vector4_f32[1], vector.vector4_f32[2], vector.vector4_f32[3]);
	}

	const std::filesystem::path& ExeDir()
	{
		static const std::filesystem::path folder = [] {
			wchar_t exePath[MAX_PATH];
			GetModuleFileNameW(nullptr, exePath, MAX_PATH);
			return std::filesystem::path(exePath).parent_path();
		}();
		return folder;
	}

	std::string DataPath(std::string_view relativePath)
	{
		return std::string("Data/").append(relativePath);
	}

	std::wstring DataPath(std::wstring_view relativePath)
	{
		return std::wstring(L"Data/").append(relativePath);
	}

	const std::filesystem::path& UserDataDir()
	{
		static const std::filesystem::path folder = [] {
			std::filesystem::path base = std::filesystem::current_path();	// repli si le dossier Windows est introuvable
			PWSTR localAppData = nullptr;
			if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_CREATE, nullptr, &localAppData))) {
				base = localAppData;
			}
			CoTaskMemFree(localAppData);

			std::filesystem::path result = base / L"RocketRace";
			std::error_code ec;
			std::filesystem::create_directories(result, ec);
			return result;
		}();
		return folder;
	}

	std::filesystem::path CachePath(const std::string& dataFile, std::string_view suffix)
	{
		// shortcut: les anciennes versions d'un cache ne sont jamais supprimées ; à nettoyer si les assets changent souvent
		std::error_code ec;
		const auto date = std::filesystem::last_write_time(dataFile, ec).time_since_epoch().count();
		const auto size = std::filesystem::file_size(dataFile, ec);

		std::filesystem::path relative = std::filesystem::path(dataFile).lexically_relative("Data");
		relative += std::format(".{:x}-{:x}{}", date, size, suffix);

		std::filesystem::path result = UserDataDir() / L"Cache" / relative;
		std::filesystem::create_directories(result.parent_path(), ec);
		return result;
	}
} // namespace RocketRace
