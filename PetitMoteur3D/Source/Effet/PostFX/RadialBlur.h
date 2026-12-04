#pragma once
#include "Effet/PostFX/PostFX.h"

namespace PM3D
{
	class RadialBlur : public PostFX
	{
		float blurLevel = 0.0f;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			float		blurLevel;		// Seuil de contraste pour le flou.
			DirectX::XMFLOAT3	remplissage;	// Ne sert à rien, garanti le multiple de 16
		};

	public:
		RadialBlur() {
			InitEffet();
		}
		virtual ~RadialBlur() = default;

		void SetBlurLevel(float value) noexcept { blurLevel = value; }
		float GetBlurLevel() const noexcept { return blurLevel; }

		void InitEffet() override;
		void Draw() override;
	};
}