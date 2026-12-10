#include "stdafx.h"
#include "Effects/PostFX/SimplePostFX.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	SimplePostFX::SimplePostFX(const std::string& name)
	{
		LoadEffect(name);
		pass = effect->GetTechniqueByIndex(0)->GetPassByIndex(0);
	}

	void SimplePostFX::Draw()
	{
		DrawTo(PostFXManager::GetInstance().GetTargetRTV());
	}

	void SimplePostFX::DrawTo(ID3D11RenderTargetView* target)
	{
		DrawPass(pass, target, PostFXManager::GetInstance().GetSourceSRV());
	}
}