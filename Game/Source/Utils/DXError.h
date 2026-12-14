#pragma once

#include <filesystem>
#include <format>
#include <source_location>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

namespace RocketRace
{
	// Exception lancée quand un appel DirectX / COM échoue (ThrowIfFailed, DXCreate).
	// what() est dans l'encodage Windows (ANSI), comme les messages de la bibliothèque standard de MSVC :
	// _tWinMain l'affiche tel quel avec MessageBoxA, sans conversion.
	struct DXError : std::runtime_error
	{
		HRESULT hr;	// raison donnée par DirectX (ex. 0x80070057 = E_INVALIDARG)

		// file : fichier chargé par l'appel (texture, effet), vide sinon
		DXError(HRESULT hr, const std::source_location& location, std::wstring_view file = {})
			: std::runtime_error(Describe(hr, location, file))
			, hr(hr)
		{
		}

	private:
		static std::string Describe(HRESULT hr, const std::source_location& location, std::wstring_view file)
		{
			// system_category().message passe par FormatMessageA : texte de Windows, déjà en ANSI
			std::string message = std::format("DirectX call failed (HRESULT 0x{:08X} : {})\nat {}:{}",
				static_cast<unsigned long>(hr), std::system_category().message(hr),
				std::filesystem::path(location.file_name()).filename().string(), location.line());
			if (!file.empty())
				message += "\nfile: " + ToAnsi(file);
			return message;
		}

		// Ne lance jamais : un caractère absent de la page de code devient '?'
		static std::string ToAnsi(std::wstring_view text)
		{
			const int length = static_cast<int>(text.size());
			std::string result(::WideCharToMultiByte(CP_ACP, 0, text.data(), length, nullptr, 0, nullptr, nullptr), '\0');
			::WideCharToMultiByte(CP_ACP, 0, text.data(), length, result.data(), static_cast<int>(result.size()), nullptr, nullptr);
			return result;
		}
	};

	// Lance DXError si l'appel DirectX / COM a échoué (location = endroit de l'appel, rempli automatiquement).
	// Pour les appels qui ne créent rien (ResizeBuffers, SetDataFormat...) ; les créations passent par Utils/DXCreate.h.
	inline void ThrowIfFailed(HRESULT hr, std::source_location location = std::source_location::current())
	{
		if (FAILED(hr))
		{
			throw DXError(hr, location);
		}
	}
} // namespace RocketRace
