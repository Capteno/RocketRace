#pragma once
#include "Effects/PostFX/PostFX.h"

#include <string>

namespace RocketRace
{
	class NoParamPostFX : public PostFX
	{
	public:
		NoParamPostFX(const std::string& name);
		virtual ~NoParamPostFX() = default;

		void Draw() override;
		void DrawTo(ID3D11RenderTargetView* target);	// vers une autre cible que la texture courante (l'écran pour FinishingPostFX)
	};
}