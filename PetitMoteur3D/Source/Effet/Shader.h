#pragma once
#include "Ressource/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>

namespace PM3D
{
	class Shader
	{
	private:
		std::string name;

		ComPtr<ID3DX11Effect> pEffet;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPasse = nullptr;

	public:

		Shader(const std::string& name);

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

		ID3DX11Effect* GetEffet() const noexcept { return pEffet.Get(); }
		ID3DX11EffectTechnique* GetTechnique() const noexcept { return pTechnique; }
		ID3DX11EffectPass* GetPasse() const noexcept { return pPasse; }
	};
} // namespace PM3D
