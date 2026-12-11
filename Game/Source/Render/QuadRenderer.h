#pragma once

#include "Device/DeviceD3D11.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>

namespace RocketRace
{
	// Base des renderers qui dessinent des quads texturés avec un effet de type Sprite (interface et particules)
	class QuadRenderer
	{
	protected:
		explicit QuadRenderer(const std::string& shaderName);
		~QuadRenderer() = default;

		void BeginDraw(ID3D11DeviceContext* context) const;	// topologie, vertex buffer, input layout et sampler
		void DrawQuad(ID3D11DeviceContext* context) const;

		DeviceD3D11* device = nullptr;

		ID3DX11EffectPass* pass = nullptr;
		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;

	private:
		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectTechnique* technique = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;
		ID3D11InputLayout* vertexLayout = nullptr;

		ComPtr<ID3D11Buffer> vertexBuffer;	// rectangle unitaire (0,0)-(1,1) en deux triangles
	};
} // namespace RocketRace
