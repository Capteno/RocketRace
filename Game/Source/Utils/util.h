#pragma once
#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

#include <filesystem>
#include <string>
#include <string_view>

namespace RocketRace
{
	inline void GetFrustumCorners(DirectX::XMMATRIX matViewProj, DirectX::XMVECTOR* outCorners) noexcept
	{
		// Inverser la matrice de vue-projection
		const DirectX::XMMATRIX matInv = DirectX::XMMatrixInverse(nullptr, matViewProj);

		// Définir les coins du frustum dans les coordonnées NDC (espace homogène)
		const DirectX::XMVECTOR frustumCorners[8] = {
			// Near plane (z = -1) and far plane (z = 1)
			DirectX::XMVectorSet(-1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-left
			DirectX::XMVectorSet(1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-right
			DirectX::XMVectorSet(1.0f,  1.0f, 0.0f, 1.0f), // Near top-right
			DirectX::XMVectorSet(-1.0f,  1.0f, 0.0f, 1.0f), // Near top-left
			DirectX::XMVectorSet(-1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-left
			DirectX::XMVectorSet(1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-right
			DirectX::XMVectorSet(1.0f,  1.0f,  1.0f, 1.0f), // Far top-right
			DirectX::XMVectorSet(-1.0f,  1.0f,  1.0f, 1.0f)  // Far top-left
		};

		// Transformer les coins du frustum en coordonnées monde
		for (int i = 0; i < 8; ++i) {
			outCorners[i] = DirectX::XMVector4Transform(frustumCorners[i], matInv);
			outCorners[i] = DirectX::XMVectorDivide(outCorners[i], DirectX::XMVectorSplatW(outCorners[i]));	// division perspective
		}
	}

	physx::PxVec3 XMVECTORToPxVec3(DirectX::XMVECTOR vector);

	DirectX::XMVECTOR PxVec3ToXMVECTOR(physx::PxVec3 vector) noexcept;

	physx::PxVec3 PXtoDX(physx::PxVec3 vector);

	DirectX::XMVECTOR PXtoDX(DirectX::XMVECTOR vector) noexcept;

	const std::filesystem::path& ExeDir();

	// Fichier du jeu sous Data/ : chemin relatif au dossier de travail (Game/ en dev, dossier de l'exe une fois packagé)
	std::string DataPath(std::string_view relativePath);
	std::wstring DataPath(std::wstring_view relativePath);

	// Dossier des fichiers écrits par le jeu (save, imgui.ini, caches) : %LOCALAPPDATA%\RocketRace, créé au besoin
	const std::filesystem::path& UserDataDir();

	// Cache dérivé d'un fichier de Data/ : UserDataDir()/Cache/<chemin du fichier>.<date-taille de la source><suffix>.
	// La date et la taille dans le nom invalident le cache dès que la source change.
	std::filesystem::path CachePath(const std::string& dataFile, std::string_view suffix);
} // namespace RocketRace
