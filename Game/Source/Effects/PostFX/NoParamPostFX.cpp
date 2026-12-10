#include "stdafx.h"
#include "Effects/PostFX/NoParamPostFX.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	NoParamPostFX::NoParamPostFX(const std::string& name)
	{
		LoadEffect(name);
		pass = effect->GetTechniqueByIndex(0)->GetPassByIndex(0);
	}

	void NoParamPostFX::Draw()
	{
		DrawTo(PostFXManager::GetInstance().GetCurrentRTV());
	}

	void NoParamPostFX::DrawTo(ID3D11RenderTargetView* target)
	{
		DrawPass(pass, target, PostFXManager::GetInstance().GetCurrentSRV());
	}
}