#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	class FXAA : public PostFX
	{
		ComPtr<ID3D11Texture2D> pPostFXTexture1;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRV1;
		ComPtr<ID3D11RenderTargetView> pPostFXRTV1;

		ID3DX11EffectPass* LumaPass = nullptr;
		ID3DX11EffectPass* blurPass = nullptr;

		// Trims the algorithm from processing darks.
		//   0.0833 - upper limit (default, the start of visible unfiltered edges)
		//   0.0625 - high quality (faster)
		//   0.0312 - visible limit (slower)
		float contrastThreshold = 0.0833f; // Seuil de contraste pour le flou.

		// The minimum amount of local contrast required to apply algorithm.
		//   0.333 - too little (faster)
		//   0.250 - low quality
		//   0.166 - default
		//   0.125 - high quality 
		//   0.063 - overkill (slower)
		float relativeThreshold = 0.166f; // Seuil de contraste relatif pour le flou.

		// Choose the amount of sub-pixel aliasing removal.
		// This can effect sharpness.
		//   1.00 - upper limit (softer)
		//   0.75 - default amount of filtering
		//   0.50 - lower limit (sharper, less sub-pixel aliasing removal)
		//   0.25 - almost off
		//   0.00 - completely off
		float subpixelBlending = 1.0f;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			float		contrastTreshold;		// Seuil de contraste pour le flou.
			float		relativeThreshold;		// Seuil de contraste relatif pour le flou.
			float		subpixelBlending;		// Choix du niveau de flou.
			float		padding;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		FXAA() {
			InitEffect();
		}
		virtual ~FXAA() = default;

		void SetContrastThreshold(float value) noexcept { contrastThreshold = value; }
		void SetRelativeThreshold(float value) noexcept { relativeThreshold = value; }
		void SetSubpixelBlending(float value) noexcept { subpixelBlending = value; }

		float GetContrastThreshold() const noexcept { return contrastThreshold; }
		float GetRelativeThreshold() const noexcept { return relativeThreshold; }
		float GetSubpixelBlending() const noexcept { return subpixelBlending; }

		void InitEffect() override;
		void UpdateSize();
		void Draw() override;
	};
}