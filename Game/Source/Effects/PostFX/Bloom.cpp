#include "stdafx.h"
#include "Effects/PostFX/Bloom.h"

#include "Effects/PostFX/PostFXManager.h"

namespace RocketRace
{
	Bloom::Bloom()
	{
		LoadEffect("Bloom");
		CreateParams<BloomParams>();
		sourceTexture2 = effect->GetVariableByName("bloomTexture")->AsShaderResource();

		ID3DX11EffectTechnique* technique = effect->GetTechniqueByName("Bloom");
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
		UpdateParams(BloomParams{ .bloomIntensityHL = bloomIntensityHL, .bloomIntensityRL = bloomIntensityRL, .blurRadius = blurRadius });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(extractPass, brightTarget.rtv.Get(), manager.GetSourceSRV());
		DrawPass(blurHPass, blurTarget.rtv.Get(), brightTarget.srv.Get());
		DrawPass(blurVPass, brightTarget.rtv.Get(), blurTarget.srv.Get());
		DrawPass(combinePass, manager.GetTargetRTV(), manager.GetSourceSRV(), brightTarget.srv.Get());	// scène + bloom
	}
}