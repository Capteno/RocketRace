#pragma once 
#include "Device/DeviceD3D11.h"

namespace RocketRace
{
	class PostFX {
	protected:
		DeviceD3D11* device = nullptr;

		ComPtr<ID3D11Buffer> constantBuffer;

		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectPass* pass = nullptr;

	public:
		PostFX();

		virtual ~PostFX() = default;

		virtual void Draw() = 0;

		// Pas de vertex buffer : FullscreenVS (PostFX.fxh) génère le triangle à partir de SV_VertexID.
		void SetupRenderContext(ID3D11DeviceContext* ctx)
		{
			ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
			ctx->IASetInputLayout(nullptr);
		}
	};
}
