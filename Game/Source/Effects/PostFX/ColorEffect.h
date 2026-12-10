#pragma once
#include "Effects/PostFX/PostFX.h"
#include "Effects/PostFX/RenderTarget.h"

#include <chrono>

namespace RocketRace
{
	class ColorEffect : public PostFX
	{
	private:
		std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();	// le cycle de couleurs suit le temps réel, pas le nombre d'images

		DirectX::XMVECTOR GetColor() const noexcept;

		RenderTarget edgesTarget;	// contours colorés nets
		RenderTarget blurTarget;	// flou horizontal
		RenderTarget haloTarget;	// flou complet

		ID3DX11EffectPass* colorPass = nullptr;
		ID3DX11EffectPass* blurHPass = nullptr;
		ID3DX11EffectPass* blurVPass = nullptr;
		ID3DX11EffectPass* combinePass = nullptr;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMVECTOR	color;		// Couleur à comparer.
		};

	public:
		ColorEffect();
		virtual ~ColorEffect() = default;

		void Draw() override;

		void UpdateSize();
	};
}