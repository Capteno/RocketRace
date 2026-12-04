#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	class ColorEffect : public PostFX
	{
	private:
		int time = 0;

		DirectX::XMVECTOR GetColor() const noexcept;
		void UpdateSize();

		ComPtr<ID3D11Texture2D> pPostFXTexture1;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV1;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV1;

		ComPtr<ID3D11Texture2D> pPostFXTexture2;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV2;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV2;

		ComPtr<ID3D11Texture2D> pPostFXTexture3;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV3;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV3;

		ID3DX11EffectPass* colorPass = nullptr;
		ID3DX11EffectPass* blurHPass = nullptr;
		ID3DX11EffectPass* blurVPass = nullptr;
		ID3DX11EffectPass* combinePass = nullptr;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMVECTOR	color;		// Couleur à comparer.
		};

	public:
		ColorEffect() {
			InitEffect();
		}

		virtual ~ColorEffect() = default;

		void InitEffect() override;

		void Draw() override;

		
	};
}