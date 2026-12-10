#pragma once

#include "Device/DeviceD3D11.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/ColorEffect.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/NoParamPostFX.h"
#include "Effects/PostFX/RadialBlur.h"
#include "Utils/DXCreate.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class PostFXManager : public Singleton<PostFXManager>
	{
	private:
		ID3D11Device* d3dDevice = nullptr;
		DeviceD3D11* device = nullptr;

		ComPtr<ID3D11Texture2D> postFXTextureA;
		ComPtr<ID3D11ShaderResourceView> postFXSRVA;
		ComPtr<ID3D11RenderTargetView> postFXRTVA;

		ComPtr<ID3D11Texture2D> postFXTextureB;
		ComPtr<ID3D11ShaderResourceView> postFXSRVB;
		ComPtr<ID3D11RenderTargetView> postFXRTVB;

		enum class TextureIndex {
			A,
			B
		};

		TextureIndex currentTexture = TextureIndex::A;

		std::unique_ptr<NoParamPostFX> finishingPostFX;

		std::unique_ptr<NoParamPostFX>	pixelation;
		std::unique_ptr<NoParamPostFX>	distortion;
		std::unique_ptr<RadialBlur>		radialBlur;
		std::unique_ptr<NoParamPostFX>	cursedRadialBlur;
		std::unique_ptr<ColorEffect>	invColor;
		std::unique_ptr<Bloom>			bloom;
		std::unique_ptr<FXAA>			fxaa;

		bool isPixelationEnabled		= false;
		bool isDistortionEnabled		= false;
		bool isRadialBlurEnabled		= false;
		bool isCursedRadialBlurEnabled	= false;
		bool isBloomEnabled				= false;
		bool isFXAAEnabled				= true;
		bool isInvColorEnabled			= false;

	public:
		void SetPixelationEnabled(bool value) noexcept		{ isPixelationEnabled = value; }
		void SetDistortionEnabled(bool value) noexcept			{ isDistortionEnabled = value; }
		void SetRadialBlurEnabled(bool value) noexcept			{ isRadialBlurEnabled = value; }
		void SetCursedRadialBlurEnabled(bool value) noexcept	{ isCursedRadialBlurEnabled = value; }
		void SetBloomEnabled(bool value) noexcept				{ isBloomEnabled = value; }
		void SetFXAAEnabled(bool value) noexcept				{ isFXAAEnabled = value; }
		void SetInvColorEnabled(bool value) noexcept			{ isInvColorEnabled = value; }

		bool IsPixelationEnabled() const noexcept		{ return isPixelationEnabled; }
		bool IsDistortionEnabled() const noexcept			{ return isDistortionEnabled; }
		bool IsRadialBlurEnabled() const noexcept			{ return isRadialBlurEnabled; }
		bool IsCursedRadialBlurEnabled() const noexcept	{ return isCursedRadialBlurEnabled; }
		bool IsBloomEnabled() const noexcept				{ return isBloomEnabled; }
		bool IsFXAAEnabled() const noexcept				{ return isFXAAEnabled; }
		bool IsInvColorEnabled() const noexcept			{ return isInvColorEnabled; }

		std::unique_ptr<FXAA>& GetFXAAPostFX() noexcept { return fxaa; }
		std::unique_ptr<Bloom>& GetBloomPostFX() noexcept { return bloom; }
		std::unique_ptr<RadialBlur>& GetRadialBlurPostFX() noexcept { return radialBlur; }

		void Init();

		void UpdateSize(int width, int height);

		void SwitchTexture() noexcept { currentTexture = (currentTexture == TextureIndex::A) ? TextureIndex::B : TextureIndex::A; }

		ID3D11ShaderResourceView* GetCurrentSRV() const noexcept { 
			return (currentTexture == TextureIndex::A) ? postFXSRVB.Get() : postFXSRVA.Get(); 
		}

		ID3D11RenderTargetView* GetCurrentRTV() noexcept {
			return (currentTexture == TextureIndex::A) ? postFXRTVA.Get() : postFXRTVB.Get(); 
		}

		void BeginRenderPostFX();

		void PreparePostFX();

		void EndRenderPostFX();

		void Apply();
	};
} // namespace RocketRace
