#include "stdafx.h"
#include "Effects/PostFX/Bloom.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	Bloom::Bloom()
	{
		LoadEffect("Bloom");
		CreateParams<PostFXParams>();

		ID3DX11EffectTechnique* technique = effect->GetTechniqueByName("BloomEffect");
		extractPass = technique->GetPassByName("ExtractBrightAreas");
		blurHPass = technique->GetPassByName("BlurHorizontal");
		blurVPass = technique->GetPassByName("BlurVertical");
		combinePass = technique->GetPassByName("Combine");

		UpdateSize();
	}

	void Bloom::UpdateSize()
	{
		brightTarget.Create(device->GetD3DDevice(), device->GetWidth(), device->GetHeight());
		blurTarget.Create(device->GetD3DDevice(), device->GetWidth(), device->GetHeight());
	}

	void Bloom::Draw()
	{
		UpdateParams(PostFXParams{ .bloomIntensityHL = bloomIntensityHL, .bloomIntensityRL = bloomIntensityRL, .blurRadius = blurRadius });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(extractPass, brightTarget.rtv.Get(), manager.GetCurrentSRV());
		DrawPass(blurHPass, blurTarget.rtv.Get(), brightTarget.srv.Get());
		DrawPass(blurVPass, brightTarget.rtv.Get(), blurTarget.srv.Get());
		DrawPass(combinePass, manager.GetCurrentRTV(), manager.GetCurrentSRV(), brightTarget.srv.Get());	// scène + bloom
	}
}