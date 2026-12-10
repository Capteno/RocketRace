#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Effects/PostFX/RenderTarget.h"

namespace RocketRace
{
	class Bloom : public PostFX
	{
		RenderTarget brightTarget;	// zones lumineuses, puis bloom flouté
		RenderTarget blurTarget;	// flou horizontal

		ID3DX11EffectPass* extractPass = nullptr;
		ID3DX11EffectPass* blurHPass = nullptr;
		ID3DX11EffectPass* blurVPass = nullptr;
		ID3DX11EffectPass* combinePass = nullptr;

		float	bloomIntensityHL = 2.0f; // Intensité du bloom des headlights.
		float	bloomIntensityRL = 1.0f; // Intensité du bloom des rearlights.
		int		blurRadius		= 5;     // Rayon de flou.

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			float		bloomIntensityHL;		// Intensité du bloom des headlights.
			float		bloomIntensityRL;		// Intensité du bloom des rearlights.
			int			blurRadius;				// Rayon de flou.
			float		padding;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		Bloom();
		virtual ~Bloom() = default;

		void SetBloomIntensityHL(float value) noexcept { bloomIntensityHL = value; }
		void SetBloomIntensityRL(float value) noexcept { bloomIntensityRL = value; }
		void SetBlurRadius(int value) noexcept { blurRadius = value; }

		float GetBloomIntensityHL() const noexcept { return bloomIntensityHL; }
		float GetBloomIntensityRL() const noexcept { return bloomIntensityRL; }
		int GetBlurRadius() const noexcept { return blurRadius; }

		void UpdateSize();

		void Draw() override;
	};
}