#include "stdafx.h"
#include "Effects/PostFX/FXAA.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	FXAA::FXAA()
	{
		LoadEffect("FXAA");
		CreateParams<PostFXParams>();
		pass = effect->GetTechniqueByName("FXAAEffect")->GetPassByName("Blur");
	}

	void FXAA::Draw()
	{
		UpdateParams(PostFXParams{ .contrastTreshold = contrastThreshold, .relativeThreshold = relativeThreshold, .subpixelBlending = subpixelBlending });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(pass, manager.GetCurrentRTV(), manager.GetCurrentSRV());
	}
}