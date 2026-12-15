#pragma once 
#include "Device/DeviceD3D11.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>

namespace RocketRace
{
	class PostFX {
	protected:
		DeviceD3D11* device = nullptr;

		ComPtr<ID3D11Buffer> constantBuffer;

		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectPass* pass = nullptr;

		// Cherchées une seule fois dans LoadEffect : GetVariableByName parcourt les variables de l'effet par leur nom
		ID3DX11EffectShaderResourceVariable* sourceTexture = nullptr;
		ID3DX11EffectShaderResourceVariable* sourceTexture2 = nullptr;	// bloomTexture ou edgesTexture, lue par Bloom et RainbowOutline

		void LoadEffect(const std::string& name);

		// Crée le constant buffer « param » et le lie à l'effet une fois pour toutes
		template <class Params>
		void CreateParams()
		{
			constantBuffer = DXCreate::CreateConstantBuffer<Params>(device->GetD3DDevice());
			effect->GetConstantBufferByName("Params")->SetConstantBuffer(constantBuffer.Get());
		}

		template <class Params>
		void UpdateParams(const Params& params)
		{
			device->GetImmediateContext()->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &params, 0, 0);
		}

		// Une passe plein écran : lit source (et source2), écrit dans target
		void DrawPass(ID3DX11EffectPass* fxPass, ID3D11RenderTargetView* target,
			ID3D11ShaderResourceView* source, ID3D11ShaderResourceView* source2 = nullptr);

	public:
		PostFX();
		virtual ~PostFX() = default;

		virtual void Draw() = 0;
	};
}