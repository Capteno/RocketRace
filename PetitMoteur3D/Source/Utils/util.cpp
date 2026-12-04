#include "stdafx.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <filesystem>

using namespace DirectX;
using namespace physx;

namespace PM3D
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

	const std::filesystem::path& DossierExe()
	{
		static const std::filesystem::path dossier = [] {
			wchar_t chemin[MAX_PATH];
			GetModuleFileNameW(nullptr, chemin, MAX_PATH);
			return std::filesystem::path(chemin).parent_path();
		}();
		return dossier;
	}
} // namespace PM3D
