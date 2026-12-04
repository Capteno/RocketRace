#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	class Bloom : public PostFX
	{
		ComPtr<ID3D11Texture2D> pPostFXTexture1;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV1;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV1;

		ComPtr<ID3D11Texture2D> pPostFXTexture2;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV2;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV2;

		ID3DX11EffectPass* extractPass = nullptr;
		ID3DX11EffectPass* blurHPass = nullptr;
		ID3DX11EffectPass* blurVPass = nullptr;
		ID3DX11EffectPass* combinePass = nullptr;

		float	bloomIntensityHL = 2.0f; // Intensité du bloom des headlights.
		float	bloomIntensityRL = 1.0f; // Intensité du bloom des rearlights.
		int		blurRadius		= 5;     // Rayon de flou.

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			float		BloomIntensityHL;		// Intensité du bloom des headlights.
			float		BloomIntensityRL;		// Intensité du bloom des rearlights.
			int			BlurRadius;				// Rayon de flou.
			float		padding;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		Bloom() {
			InitEffect();
		}
		virtual ~Bloom() = default;

		void SetBloomIntensityHL(float value) noexcept { bloomIntensityHL = value; }
		void SetBloomIntensityRL(float value) noexcept { bloomIntensityRL = value; }
		void SetBlurRadius(int value) noexcept { blurRadius = value; }

		float GetBloomIntensityHL() const noexcept { return bloomIntensityHL; }
		float GetBloomIntensityRL() const noexcept { return bloomIntensityRL; }
		int GetBlurRadius() const noexcept { return blurRadius; }

		void InitEffect() override;
		void UpdateSize();

		void Draw() override;
	};
}