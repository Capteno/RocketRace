#pragma once

#include "Device/DeviceD3D11.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/RainbowOutline.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/SimplePostFX.h"
#include "Effects/PostFX/RadialBlur.h"
#include "Effects/PostFX/RenderTarget.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class PostFXManager : public Singleton<PostFXManager>
	{
	private:
		ID3D11Device* d3dDevice = nullptr;
		DeviceD3D11* device = nullptr;

		RenderTarget targetA;
		RenderTarget targetB;

		enum class TextureIndex {
			A,
			B
		};

		TextureIndex currentTexture = TextureIndex::A;

		std::unique_ptr<SimplePostFX> finishingPostFX;

		std::unique_ptr<SimplePostFX>	pixelation;
		std::unique_ptr<SimplePostFX>	distortion;
		std::unique_ptr<RadialBlur>		radialBlur;
		std::unique_ptr<SimplePostFX>	cursedRadialBlur;
		std::unique_ptr<RainbowOutline>	rainbowOutline;
		std::unique_ptr<Bloom>			bloom;
		std::unique_ptr<FXAA>			fxaa;

		bool isPixelationEnabled		= false;
		bool isDistortionEnabled		= false;
		bool isRadialBlurEnabled		= false;
		bool isCursedRadialBlurEnabled	= false;
		bool isBloomEnabled				= false;
		bool isFXAAEnabled				= true;
		bool isRainbowOutlineEnabled			= false;

	public:
		void SetPixelationEnabled(bool value) noexcept		{ isPixelationEnabled = value; }
		void SetDistortionEnabled(bool value) noexcept			{ isDistortionEnabled = value; }
		void SetRadialBlurEnabled(bool value) noexcept			{ isRadialBlurEnabled = value; }
		void SetCursedRadialBlurEnabled(bool value) noexcept	{ isCursedRadialBlurEnabled = value; }
		void SetBloomEnabled(bool value) noexcept				{ isBloomEnabled = value; }
		void SetFXAAEnabled(bool value) noexcept				{ isFXAAEnabled = value; }
		void SetRainbowOutlineEnabled(bool value) noexcept			{ isRainbowOutlineEnabled = value; }

		bool IsPixelationEnabled() const noexcept		{ return isPixelationEnabled; }
		bool IsDistortionEnabled() const noexcept			{ return isDistortionEnabled; }
		bool IsRadialBlurEnabled() const noexcept			{ return isRadialBlurEnabled; }
		bool IsCursedRadialBlurEnabled() const noexcept	{ return isCursedRadialBlurEnabled; }
		bool IsBloomEnabled() const noexcept				{ return isBloomEnabled; }
		bool IsFXAAEnabled() const noexcept				{ return isFXAAEnabled; }
		bool IsRainbowOutlineEnabled() const noexcept			{ return isRainbowOutlineEnabled; }

		std::unique_ptr<FXAA>& GetFXAAPostFX() noexcept { return fxaa; }
		std::unique_ptr<Bloom>& GetBloomPostFX() noexcept { return bloom; }
		std::unique_ptr<RadialBlur>& GetRadialBlurPostFX() noexcept { return radialBlur; }

		void Init();

		void UpdateSize(int width, int height);

		void SwapTargets() noexcept { currentTexture = (currentTexture == TextureIndex::A) ? TextureIndex::B : TextureIndex::A; }

		ID3D11ShaderResourceView* GetSourceSRV() const noexcept { 
			return (currentTexture == TextureIndex::A) ? targetB.srv.Get() : targetA.srv.Get();
		}

		ID3D11RenderTargetView* GetTargetRTV() noexcept {
			return (currentTexture == TextureIndex::A) ? targetA.rtv.Get() : targetB.rtv.Get();
		}

		void BeginRenderPostFX();

		void EndRenderPostFX();

		void Apply();
	};
} // namespace RocketRace