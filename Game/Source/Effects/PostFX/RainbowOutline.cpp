#include "stdafx.h"
#include "Effects/PostFX/RainbowOutline.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Utils/Constants.h"

#include <cmath>

using namespace DirectX;

namespace RocketRace
{
	RainbowOutline::RainbowOutline()
	{
		LoadEffect("RainbowOutline");
		CreateParams<RainbowOutlineParams>();
		sourceTexture2 = effect->GetVariableByName("edgesTexture")->AsShaderResource();

		ID3DX11EffectTechnique* technique = effect->GetTechniqueByName("RainbowOutline");
		colorPass = technique->GetPassByName("Color");
		blurHPass = technique->GetPassByName("BlurHorizontal");
		blurVPass = technique->GetPassByName("BlurVertical");
		combinePass = technique->GetPassByName("Combine");

		UpdateSize();
	}

	void RainbowOutline::UpdateSize()
	{
		edgesTarget.Create(device->GetD3DDevice(), device->GetWidth(), device->GetHeight());
		blurTarget.Create(device->GetD3DDevice(), device->GetWidth(), device->GetHeight());
		haloTarget.Create(device->GetD3DDevice(), device->GetWidth(), device->GetHeight());
	}

	void RainbowOutline::Draw()
	{
		UpdateParams(RainbowOutlineParams{ .color = GetColor() });

		PostFXManager& manager = PostFXManager::GetInstance();
		DrawPass(colorPass, edgesTarget.rtv.Get(), manager.GetSourceSRV());
		DrawPass(blurHPass, blurTarget.rtv.Get(), edgesTarget.srv.Get());
		DrawPass(blurVPass, haloTarget.rtv.Get(), blurTarget.srv.Get());
		DrawPass(combinePass, manager.GetTargetRTV(), haloTarget.srv.Get(), edgesTarget.srv.Get());	// halo + contours nets
	}

	XMVECTOR RainbowOutline::GetColor() const noexcept
	{
		const float speed = 0.01f * FRAMES_PER_SECOND;	// cycles par seconde (0,02 par image à 60 FPS)
		const float intensity = 1.0f;
		const float time = std::chrono::duration<float>(std::chrono::steady_clock::now() - startTime).count();

		// Fréquence de variation
		const float omega = speed * 2.0f * XM_PI;

		// RGB basé sur les sinusoïdes déphasées
		float r = intensity * (sin(omega * time) + 1.0f) / 2.0f;              // Rouge
		float g = intensity * (sin(omega * time + 2.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Vert
		float b = intensity * (sin(omega * time + 4.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Bleu

		return XMVectorSet(r, g, b, 1.0f);
	}
}