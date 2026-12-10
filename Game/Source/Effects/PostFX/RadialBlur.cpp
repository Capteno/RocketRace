#include "stdafx.h"
#include "Effects/PostFX/RadialBlur.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	RadialBlur::RadialBlur()
	{
		LoadEffect("RadialBlur");
		CreateParams<RadialBlurParams>();
		pass = effect->GetTechniqueByName("RadialBlur")->GetPassByName("RadialBlur");
	}

	void RadialBlur::Draw()
	{
		UpdateParams(RadialBlurParams{ .blurLevel = blurLevel });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(pass, manager.GetTargetRTV(), manager.GetSourceSRV());
	}
}