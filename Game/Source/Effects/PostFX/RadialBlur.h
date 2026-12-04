#pragma once
#include "Effects/PostFX/PostFX.h"

namespace RocketRace
{
	class RadialBlur : public PostFX
	{
		float blurLevel = 0.0f;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			float		blurLevel;		// Seuil de contraste pour le flou.
			DirectX::XMFLOAT3	padding;	// Ne sert à rien, garanti le multiple de 16
		};

	public:
		RadialBlur() {
			InitEffect();
		}
		virtual ~RadialBlur() = default;

		void SetBlurLevel(float value) noexcept { blurLevel = value; }
		float GetBlurLevel() const noexcept { return blurLevel; }

		void InitEffect() override;
		void Draw() override;
	};
}