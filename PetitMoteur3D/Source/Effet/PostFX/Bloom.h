#pragma once
#include "Effet/PostFX/PostFX.h"

namespace PM3D
{
	class Bloom : public PostFX
	{
		ID3D11Texture2D* pPostFXTexture1 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV1 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV1 = nullptr;

		ID3D11Texture2D* pPostFXTexture2 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV2 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV2 = nullptr;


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
			float		remplissage;			// Ne sert à rien, garanti le multiple de 16
		};


	public:
		Bloom() {
			InitEffet();
		}
		virtual ~Bloom() {
			DXRelacher(pPostFXTexture1);
			DXRelacher(pPostFXRTV1);
			DXRelacher(pPostFXSRV1);

			DXRelacher(pPostFXTexture2);
			DXRelacher(pPostFXRTV2);
			DXRelacher(pPostFXSRV2);
		}

		void SetBloomIntensityHL(float value) noexcept { bloomIntensityHL = value; }
		void SetBloomIntensityRL(float value) noexcept { bloomIntensityRL = value; }
		void SetBlurRadius(int value) noexcept { blurRadius = value; }

		float GetBloomIntensityHL() const noexcept { return bloomIntensityHL; }
		float GetBloomIntensityRL() const noexcept { return bloomIntensityRL; }
		int GetBlurRadius() const noexcept { return blurRadius; }

		void InitEffet() override;
		void UpdateSize();

		void Draw() override;
	};
}