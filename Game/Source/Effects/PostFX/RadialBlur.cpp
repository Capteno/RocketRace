#include "stdafx.h"
#include "Effects/PostFX/RadialBlur.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	RadialBlur::RadialBlur()
	{
		LoadEffect("RadialBlur");
		CreateParams<PostFXParams>();
		pass = effect->GetTechniqueByName("RadialBlur")->GetPassByName("RadialBlur");
	}

	void RadialBlur::Draw()
	{
		UpdateParams(PostFXParams{ .blurLevel = blurLevel });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(pass, manager.GetCurrentRTV(), manager.GetCurrentSRV());
	}
}