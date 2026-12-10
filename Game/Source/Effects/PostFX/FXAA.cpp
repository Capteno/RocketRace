#include "stdafx.h"
#include "Effects/PostFX/FXAA.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	FXAA::FXAA()
	{
		LoadEffect("FXAA");
		CreateParams<FxaaParams>();
		pass = effect->GetTechniqueByName("FXAA")->GetPassByName("FXAA");
	}

	void FXAA::Draw()
	{
		UpdateParams(FxaaParams{ .contrastTreshold = contrastThreshold, .relativeThreshold = relativeThreshold, .subpixelBlending = subpixelBlending });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(pass, manager.GetTargetRTV(), manager.GetSourceSRV());
	}
}