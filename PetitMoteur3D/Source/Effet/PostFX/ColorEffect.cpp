#include "stdafx.h"
#include "Effet/PostFX/ColorEffect.h"

#include "Effet/PostFX/PostFXManager.h"
#include "Effet/Shader.h"
#include "Effet/ShaderManager.h"
#include "MeshObject/Sommet.h"
#include "Utils/Constantes.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <cmath>

using namespace DirectX;

namespace PM3D
{
	void ColorEffect::InitEffet()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		// Création d’un tampon pour les constantes du VS
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(PostFXParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pConstantBuffer = DXCreate::Buffer(pD3DDevice, bd, nullptr, 0);

		// ================== Shader ==================
		pEffet = ShaderManager::GetInstance().GetShader("InvColor").GetEffet();

		colorPass = pEffet->GetTechniqueByName("ColorEffect")->GetPassByName("Color");
		blurHPass = pEffet->GetTechniqueByName("ColorEffect")->GetPassByName("BlurHorizontal");
		blurVPass = pEffet->GetTechniqueByName("ColorEffect")->GetPassByName("BlurVertical");
		combinePass = pEffet->GetTechniqueByName("ColorEffect")->GetPassByName("Combine");

		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		colorPass->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, Sommet::layout, Sommet::numElements, vsCodePtr, vsCodeLen, DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void ColorEffect::UpdateSize()
	{
		int width = pDispositif->GetLargeur();
		int height = pDispositif->GetHauteur();

		D3D11_TEXTURE2D_DESC postFXDesc;
		ZeroMemory(&postFXDesc, sizeof(postFXDesc));
		postFXDesc.Width = width;
		postFXDesc.Height = height;
		postFXDesc.MipLevels = 1;
		postFXDesc.ArraySize = 1;
		postFXDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		postFXDesc.SampleDesc.Count = 1;
		postFXDesc.SampleDesc.Quality = 0;
		postFXDesc.Usage = D3D11_USAGE_DEFAULT;
		postFXDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
		postFXDesc.CPUAccessFlags = 0;
		postFXDesc.MiscFlags = 0;

		D3D11_RENDER_TARGET_VIEW_DESC descPostFXRTV;
		ZeroMemory(&descPostFXRTV, sizeof(descPostFXRTV));
		descPostFXRTV.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		descPostFXRTV.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
		descPostFXRTV.Texture2D.MipSlice = 0;

		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		srvDesc.Texture2D.MostDetailedMip = 0;

		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		pPostFXTexture1 = DXCreate::Texture2D(pD3DDevice, postFXDesc, nullptr, DXE_ERREURCREATIONTEXTURE);
		pPostFXRTV1 = DXCreate::RenderTargetView(pD3DDevice, pPostFXTexture1.Get(), &descPostFXRTV, DXE_ERREURCREATIONRENDERTARGET);
		pPostFXSRV1 = DXCreate::ShaderResourceView(pD3DDevice, pPostFXTexture1.Get(), &srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		pPostFXTexture2 = DXCreate::Texture2D(pD3DDevice, postFXDesc, nullptr, DXE_ERREURCREATIONTEXTURE);
		pPostFXRTV2 = DXCreate::RenderTargetView(pD3DDevice, pPostFXTexture2.Get(), &descPostFXRTV, DXE_ERREURCREATIONRENDERTARGET);
		pPostFXSRV2 = DXCreate::ShaderResourceView(pD3DDevice, pPostFXTexture2.Get(), &srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		pPostFXTexture3 = DXCreate::Texture2D(pD3DDevice, postFXDesc, nullptr, DXE_ERREURCREATIONTEXTURE);
		pPostFXRTV3 = DXCreate::RenderTargetView(pD3DDevice, pPostFXTexture3.Get(), &descPostFXRTV, DXE_ERREURCREATIONRENDERTARGET);
		pPostFXSRV3 = DXCreate::ShaderResourceView(pD3DDevice, pPostFXTexture3.Get(), &srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);
	}

	void ColorEffect::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture2 = pEffet->GetVariableByName("textureEntree2")->AsShaderResource();

		UpdateSize();

		time++;

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		SetupRenderContext(pImmediateContext);

		// Le constant buffer
		PostFXParams sp;
		sp.color = GetColor();

		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler->SetSampler(0, pSampleState.Get());

		

		// =============== Color ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV1.Get(), COULEUR);
		pImmediateContext->OMSetRenderTargets(1, pPostFXRTV1.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		colorPass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		colorPass->Apply(0, pImmediateContext);

		// =============== Flou horizontal ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV2.Get(), COULEUR);
		pImmediateContext->OMSetRenderTargets(1, pPostFXRTV2.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(pPostFXSRV1.Get());

		// **** Rendu de l’objet 
		blurHPass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		blurHPass->Apply(0, pImmediateContext);

		// =============== Flou vertical ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV3.Get(), COULEUR);
		pImmediateContext->OMSetRenderTargets(1, pPostFXRTV3.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(pPostFXSRV2.Get());

		// **** Rendu de l’objet 
		blurVPass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		blurVPass->Apply(0, pImmediateContext);

		// =============== Combine ===============
		ID3D11RenderTargetView* pPostFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		pImmediateContext->ClearRenderTargetView(pPostFXRTV, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);

		variablePostFXTexture->SetResource(pPostFXSRV3.Get());
		variablePostFXTexture2->SetResource(pPostFXSRV1.Get());

		// **** Rendu de l’objet 
		combinePass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		DetachTexture(variablePostFXTexture2);
		combinePass->Apply(0, pImmediateContext);
	}

	XMVECTOR ColorEffect::GetColor() const noexcept
	{
		float speed = 0.02f;
		float intensity = 1.0f;

		// Fréquence de variation
		float omega = speed * 2.0f * XM_PI;

		// RGB basé sur les sinusoïdes déphasées
		float r = intensity * (sin(omega * time) + 1.0f) / 2.0f;              // Rouge
		float g = intensity * (sin(omega * time + 2.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Vert
		float b = intensity * (sin(omega * time + 4.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Bleu

		return XMVectorSet(r, g, b, 1.0f);
	}
}