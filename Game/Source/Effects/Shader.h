#pragma once
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>

namespace RocketRace
{
	class Shader
	{
	private:
		std::string name;

		ComPtr<ID3DX11Effect> pEffect;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPass = nullptr;

	public:

		Shader(const std::string& name);

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

		ID3DX11Effect* GetEffect() const noexcept { return pEffect.Get(); }
		ID3DX11EffectTechnique* GetTechnique() const noexcept { return pTechnique; }
		ID3DX11EffectPass* GetPass() const noexcept { return pPass; }
	};
} // namespace RocketRace
