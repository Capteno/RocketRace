#pragma once
#include "Resources/resource.h"
#include "Utils/DXCreate.h"
#include "Utils/util.h"

#include <d3dx11effect.h>

#include <string>

namespace RocketRace
{
	class Shader
	{
	private:
		std::string name;

		ComPtr<ID3DX11Effect> pEffect;
		ComPtr<ID3D11InputLayout> pVertexLayout;

		void CreateInputLayout(ID3DX11EffectPass* pILPass, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements);

	public:
		Shader(const std::string& name, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements);

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

		ID3DX11Effect* GetEffect() const noexcept { return pEffect.Get(); }
		ID3D11InputLayout* GetInputLayout() const noexcept { return pVertexLayout.Get(); }
	};
} // namespace RocketRace
