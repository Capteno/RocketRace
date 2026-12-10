#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <chrono>

namespace RocketRace
{
	class ColorEffect : public PostFX
	{
	private:
		std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();	// le cycle de couleurs suit le temps réel, pas le nombre d'images

		DirectX::XMVECTOR GetColor() const noexcept;

		ComPtr<ID3D11Texture2D> postFXTexture1;
		ComPtr<ID3D11ShaderResourceView> postFXSRV1;
		ComPtr<ID3D11RenderTargetView> postFXRTV1;

		ComPtr<ID3D11Texture2D> postFXTexture2;
		ComPtr<ID3D11ShaderResourceView> postFXSRV2;
		ComPtr<ID3D11RenderTargetView> postFXRTV2;

		ComPtr<ID3D11Texture2D> postFXTexture3;
		ComPtr<ID3D11ShaderResourceView> postFXSRV3;
		ComPtr<ID3D11RenderTargetView> postFXRTV3;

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

		void InitEffect();

		void Draw() override;

		void UpdateSize();
	};
}