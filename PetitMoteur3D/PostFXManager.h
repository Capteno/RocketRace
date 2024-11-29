#pragma once
#include <d3d11.h>
#include "Dispositif/Dispositif.h"
#include "Dispositif/DispositifD3D11.h"

#include "QuadMesh.h"
#include "Pixelisation.h"
#include "Distortion.h"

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

	QuadMesh* pQuadMesh;

	Pixelisation* pPixelisation;

	Distortion* pDistortion;

public:
	static PostFXManager& GetInstance() {
		static PostFXManager instance;
		return instance;
	}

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