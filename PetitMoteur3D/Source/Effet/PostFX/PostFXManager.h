#pragma once

#include "Effet/PostFX/NoParamPostFX.h"
#include "Effet/PostFX/Bloom.h"
#include "Effet/PostFX/FXAA.h"
#include "Effet/PostFX/ColorEffect.h"
#include "Effet/PostFX/RadialBlur.h"

using namespace PM3D;

class PostFXManager
{
private:
	PostFXManager() = default;
	~PostFXManager() = default;

	PostFXManager(PostFXManager const&) = delete;
	void operator=(PostFXManager const&) = delete;

	ID3D11Device* pD3DDevice = nullptr;
	DispositifD3D11* pDispositif = nullptr;

	ID3D11Texture2D* pPostFXTextureA = nullptr;
	ID3D11ShaderResourceView* pPostFXSRVA = nullptr;
	ID3D11RenderTargetView* pPostFXRTVA = nullptr;

	ID3D11Texture2D* pPostFXTextureB = nullptr;
	ID3D11ShaderResourceView* pPostFXSRVB = nullptr;
	ID3D11RenderTargetView* pPostFXRTVB = nullptr;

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
		return (currentTexture == TEXTURE_A) ? pPostFXSRVB : pPostFXSRVA; 
	}

	ID3D11RenderTargetView* GetCurrentRTV() noexcept {
		return (currentTexture == TEXTURE_A) ? pPostFXRTVA : pPostFXRTVB; 
	}

	void BeginRenderPostFX();

	void PreparePostFX();

	void EndRenderPostFX();

	void Apply();

	void Cleanup() noexcept;
};