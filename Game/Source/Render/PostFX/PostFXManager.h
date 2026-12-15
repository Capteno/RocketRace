#pragma once

#include "Device/DeviceD3D11.h"
#include "Render/PostFX/Bloom.h"
#include "Render/PostFX/FXAA.h"
#include "Render/PostFX/RadialBlur.h"
#include "Render/PostFX/RainbowOutline.h"
#include "Render/PostFX/RenderTarget.h"
#include "Render/PostFX/SimplePostFX.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class PostFXManager : public Singleton<PostFXManager>
	{
	private:
		enum class TextureIndex {
			A,
			B
		};

		// Périphérique
		ID3D11Device* d3dDevice = nullptr;
		DeviceD3D11* device = nullptr;

		// Cibles de rendu alternées entre les effets
		RenderTarget targetA;
		RenderTarget targetB;

		TextureIndex currentTexture = TextureIndex::A;

		// Effets
		std::unique_ptr<SimplePostFX> finishingPostFX;

		std::unique_ptr<SimplePostFX>	pixelation;
		std::unique_ptr<SimplePostFX>	distortion;
		std::unique_ptr<RadialBlur>		radialBlur;
		std::unique_ptr<SimplePostFX>	cursedRadialBlur;
		std::unique_ptr<RainbowOutline>	rainbowOutline;
		std::unique_ptr<Bloom>			bloom;
		std::unique_ptr<FXAA>			fxaa;

		// Activation des effets
		bool isPixelationEnabled		= false;
		bool isDistortionEnabled		= false;
		bool isRadialBlurEnabled		= false;
		bool isCursedRadialBlurEnabled	= false;
		bool isBloomEnabled				= false;
		bool isFXAAEnabled				= true;
		bool isRainbowOutlineEnabled	= false;

	public:
		// ===== Cycle de vie =====
		void Init();
		void UpdateSize(int width, int height);

		// ===== Rendu =====
		void BeginRenderPostFX();
		void EndRenderPostFX();
		void Apply();

		// ===== Cibles de rendu =====
		void SwapTargets() noexcept { currentTexture = (currentTexture == TextureIndex::A) ? TextureIndex::B : TextureIndex::A; }

		ID3D11ShaderResourceView* GetSourceSRV() const noexcept { return (currentTexture == TextureIndex::A) ? targetB.srv.Get() : targetA.srv.Get(); }
		ID3D11RenderTargetView* GetTargetRTV() noexcept { return (currentTexture == TextureIndex::A) ? targetA.rtv.Get() : targetB.rtv.Get(); }

		// ===== Effets =====
		FXAA& GetFXAA() noexcept { return *fxaa; }
		Bloom& GetBloom() noexcept { return *bloom; }
		RadialBlur& GetRadialBlur() noexcept { return *radialBlur; }

		// ===== Activation des effets =====
		void SetPixelationEnabled(bool value) noexcept			{ isPixelationEnabled = value; }
		void SetDistortionEnabled(bool value) noexcept			{ isDistortionEnabled = value; }
		void SetRadialBlurEnabled(bool value) noexcept			{ isRadialBlurEnabled = value; }
		void SetCursedRadialBlurEnabled(bool value) noexcept	{ isCursedRadialBlurEnabled = value; }
		void SetBloomEnabled(bool value) noexcept				{ isBloomEnabled = value; }
		void SetFXAAEnabled(bool value) noexcept				{ isFXAAEnabled = value; }
		void SetRainbowOutlineEnabled(bool value) noexcept		{ isRainbowOutlineEnabled = value; }

		bool IsPixelationEnabled() const noexcept			{ return isPixelationEnabled; }
		bool IsDistortionEnabled() const noexcept			{ return isDistortionEnabled; }
		bool IsRadialBlurEnabled() const noexcept			{ return isRadialBlurEnabled; }
		bool IsCursedRadialBlurEnabled() const noexcept		{ return isCursedRadialBlurEnabled; }
		bool IsBloomEnabled() const noexcept				{ return isBloomEnabled; }
		bool IsFXAAEnabled() const noexcept					{ return isFXAAEnabled; }
		bool IsRainbowOutlineEnabled() const noexcept		{ return isRainbowOutlineEnabled; }
	};
} // namespace RocketRace