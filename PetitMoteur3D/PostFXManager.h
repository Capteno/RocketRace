#pragma once

#include "NoParamPostFX.h"
#include "Bloom.h"
#include "FXAA.h"
#include "ColorEffect.h"
#include "RadialBlur.h"

using namespace PM3D;

class PostFXManager
{
private:
	PostFXManager() = default;
	~PostFXManager() = default;

	PostFXManager(PostFXManager const&) = delete;
	void operator=(PostFXManager const&) = delete;

	ID3D11Device* pD3DDevice;
	DispositifD3D11* pDispositif;

	ID3D11Texture2D* pPostFXTextureA;
	ID3D11ShaderResourceView* pPostFXSRVA;
	ID3D11RenderTargetView* pPostFXRTVA;

	ID3D11Texture2D* pPostFXTextureB;
	ID3D11ShaderResourceView* pPostFXSRVB;
	ID3D11RenderTargetView* pPostFXRTVB;

	enum TextureIndex {
		TEXTURE_A,
		TEXTURE_B
	};

	TextureIndex currentTexture = TEXTURE_A;

	std::unique_ptr<NoParamPostFX> pFinishingPostFX;

	std::unique_ptr<NoParamPostFX>	pPixelisation;
	std::unique_ptr<NoParamPostFX>	pDistortion;
	std::unique_ptr<RadialBlur>	pRadialBlur;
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
	static PostFXManager& GetInstance() {
		static PostFXManager instance;
		return instance;
	}

	void SetPixelisation(bool b)		{ bPixelisation = b; }
	void SetDistortion(bool b)			{ bDistortion = b; }
	void SetRadialBlur(bool b)			{ bRadialBlur = b; }
	void SetCursedRadialBlur(bool b)	{ bCursedRadialBlur = b; }
	void SetBloom(bool b)				{ bBloom = b; }
	void SetFXAA(bool b)				{ bFXAA = b; }
	void SetInvColor(bool b)			{ bInvColor = b; }

	bool GetPixelisation()			{ return bPixelisation; }
	bool GetDistortion()			{ return bDistortion; }
	bool GetRadialBlur()			{ return bRadialBlur; }
	bool GetCursedRadialBlur()		{ return bCursedRadialBlur; }
	bool GetBloom()					{ return bBloom; }
	bool GetFXAA()					{ return bFXAA; }
	bool GetInvColor()				{ return bInvColor; }

	std::unique_ptr<FXAA>& GetFXAAPostFX() { return pFXAA; }
	std::unique_ptr<Bloom>& GetBloomPostFX() { return pBloom; }
	std::unique_ptr<RadialBlur>& GetRadialBlurPostFX() { return pRadialBlur; }

	void Init();

	void UpdateSize(int width, int height);

	void SwitchTexture() { currentTexture = (currentTexture == TEXTURE_A) ? TEXTURE_B : TEXTURE_A; }

	ID3D11ShaderResourceView* GetCurrentSRV() { 
		return (currentTexture == TEXTURE_A) ? pPostFXSRVB : pPostFXSRVA; 
	}

	ID3D11RenderTargetView* GetCurrentRTV() { 
		return (currentTexture == TEXTURE_A) ? pPostFXRTVA : pPostFXRTVB; 
	}

	void BeginRenderPostFX();

	void PreparePostFX();

	void EndRenderPostFX();

	void Apply();

	void Cleanup();
};