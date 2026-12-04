#pragma once

#include "Device/DeviceD3D11.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/ColorEffect.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/NoParamPostFX.h"
#include "Effects/PostFX/RadialBlur.h"
#include "Utils/DXCreate.h"

#include <memory>

namespace RocketRace
{
	class PostFXManager
	{
	private:
		PostFXManager() = default;
		~PostFXManager() = default;

		PostFXManager(PostFXManager const&) = delete;
		void operator=(PostFXManager const&) = delete;

		ID3D11Device* pD3DDevice = nullptr;
		DeviceD3D11* pDevice = nullptr;

		ComPtr<ID3D11Texture2D> pPostFXTextureA;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRVA;
		ComPtr<ID3D11RenderTargetView> pPostFXRTVA;

		ComPtr<ID3D11Texture2D> pPostFXTextureB;
		ComPtr<ID3D11ShaderResourceView> pPostFXSRVB;
		ComPtr<ID3D11RenderTargetView> pPostFXRTVB;

		enum TextureIndex {
			TEXTURE_A,
			TEXTURE_B
		};

		TextureIndex currentTexture = TEXTURE_A;

		std::unique_ptr<NoParamPostFX> pFinishingPostFX;

		std::unique_ptr<NoParamPostFX>	pPixelisation;
		std::unique_ptr<NoParamPostFX>	pDistortion;
		std::unique_ptr<RadialBlur>		pRadialBlur;
		std::unique_ptr<NoParamPostFX>	pCursedRadialBlur;
		std::unique_ptr<ColorEffect>	pInvColor;
		std::unique_ptr<Bloom>			pBloom;
		std::unique_ptr<FXAA>			pFXAA;

		bool bPixelisation		= false;
		bool bDistortion		= false;
		bool bRadialBlur		= false;
		bool bCursedRadialBlur	= false;
		bool bBloom				= false;
		bool bFXAA				= true;
		bool bInvColor			= false;

	public:
		static PostFXManager& GetInstance() noexcept {
			static PostFXManager instance;
			return instance;
		}

		void SetPixelisation(bool b) noexcept		{ bPixelisation = b; }
		void SetDistortion(bool b) noexcept			{ bDistortion = b; }
		void SetRadialBlur(bool b) noexcept			{ bRadialBlur = b; }
		void SetCursedRadialBlur(bool b) noexcept	{ bCursedRadialBlur = b; }
		void SetBloom(bool b) noexcept				{ bBloom = b; }
		void SetFXAA(bool b) noexcept				{ bFXAA = b; }
		void SetInvColor(bool b) noexcept			{ bInvColor = b; }

		bool GetPixelisation() const noexcept		{ return bPixelisation; }
		bool GetDistortion() const noexcept			{ return bDistortion; }
		bool GetRadialBlur() const noexcept			{ return bRadialBlur; }
		bool GetCursedRadialBlur() const noexcept	{ return bCursedRadialBlur; }
		bool GetBloom() const noexcept				{ return bBloom; }
		bool GetFXAA() const noexcept				{ return bFXAA; }
		bool GetInvColor() const noexcept			{ return bInvColor; }

		std::unique_ptr<FXAA>& GetFXAAPostFX() noexcept { return pFXAA; }
		std::unique_ptr<Bloom>& GetBloomPostFX() noexcept { return pBloom; }
		std::unique_ptr<RadialBlur>& GetRadialBlurPostFX() noexcept { return pRadialBlur; }

		void Init();

		void UpdateSize(int width, int height);

		void SwitchTexture() noexcept { currentTexture = (currentTexture == TEXTURE_A) ? TEXTURE_B : TEXTURE_A; }

		ID3D11ShaderResourceView* GetCurrentSRV() const noexcept { 
			return (currentTexture == TEXTURE_A) ? pPostFXSRVB.Get() : pPostFXSRVA.Get(); 
		}

		ID3D11RenderTargetView* GetCurrentRTV() noexcept {
			return (currentTexture == TEXTURE_A) ? pPostFXRTVA.Get() : pPostFXRTVB.Get(); 
		}

		void BeginRenderPostFX();

		void PreparePostFX();

		void EndRenderPostFX();

		void Apply();

		void Cleanup() noexcept;
	};
} // namespace RocketRace
