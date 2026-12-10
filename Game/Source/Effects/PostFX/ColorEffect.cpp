#include "stdafx.h"
#include "Effects/PostFX/ColorEffect.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <cmath>

using namespace DirectX;

namespace RocketRace
{
	void ColorEffect::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(device->GetD3DDevice());

		// ================== Shader ==================
		effect = ShaderManager::GetInstance().GetShader<Vertex>("InvColor").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("InvColor").GetInputLayout();

		colorPass = effect->GetTechniqueByName("ColorEffect")->GetPassByName("Color");
		blurHPass = effect->GetTechniqueByName("ColorEffect")->GetPassByName("BlurHorizontal");
		blurVPass = effect->GetTechniqueByName("ColorEffect")->GetPassByName("BlurVertical");
		combinePass = effect->GetTechniqueByName("ColorEffect")->GetPassByName("Combine");

		UpdateSize();
	}

	void ColorEffect::UpdateSize()
	{
		int width = device->GetWidth();
		int height = device->GetHeight();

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

		ID3D11Device* d3dDevice = device->GetD3DDevice();

		postFXTexture1 = DXCreate::Texture2D(d3dDevice, postFXDesc, nullptr, DXE_ERRORCREATIONTEXTURE);
		postFXRTV1 = DXCreate::RenderTargetView(d3dDevice, postFXTexture1.Get(), &descPostFXRTV, DXE_ERRORCREATIONRENDERTARGET);
		postFXSRV1 = DXCreate::ShaderResourceView(d3dDevice, postFXTexture1.Get(), &srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);

		postFXTexture2 = DXCreate::Texture2D(d3dDevice, postFXDesc, nullptr, DXE_ERRORCREATIONTEXTURE);
		postFXRTV2 = DXCreate::RenderTargetView(d3dDevice, postFXTexture2.Get(), &descPostFXRTV, DXE_ERRORCREATIONRENDERTARGET);
		postFXSRV2 = DXCreate::ShaderResourceView(d3dDevice, postFXTexture2.Get(), &srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);

		postFXTexture3 = DXCreate::Texture2D(d3dDevice, postFXDesc, nullptr, DXE_ERRORCREATIONTEXTURE);
		postFXRTV3 = DXCreate::RenderTargetView(d3dDevice, postFXTexture3.Get(), &descPostFXRTV, DXE_ERRORCREATIONRENDERTARGET);
		postFXSRV3 = DXCreate::ShaderResourceView(d3dDevice, postFXTexture3.Get(), &srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);
	}

	void ColorEffect::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture2 = effect->GetVariableByName("textureEntree2")->AsShaderResource();

		time++;

		// Obtenir le contexte 
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		SetupRenderContext(immediateContext);

		// Le constant buffer
		PostFXParams sp;
		sp.color = GetColor();

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());
		immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler->SetSampler(0, device->GetSamplerState());

		

		// =============== Color ===============
		immediateContext->ClearRenderTargetView(postFXRTV1.Get(), CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, postFXRTV1.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		colorPass->Apply(0, immediateContext);

		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		colorPass->Apply(0, immediateContext);

		// =============== Flou horizontal ===============
		immediateContext->ClearRenderTargetView(postFXRTV2.Get(), CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, postFXRTV2.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(postFXSRV1.Get());

		// **** Rendu de l’objet 
		blurHPass->Apply(0, immediateContext);

		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		blurHPass->Apply(0, immediateContext);

		// =============== Flou vertical ===============
		immediateContext->ClearRenderTargetView(postFXRTV3.Get(), CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, postFXRTV3.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(postFXSRV2.Get());

		// **** Rendu de l’objet 
		blurVPass->Apply(0, immediateContext);

		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		blurVPass->Apply(0, immediateContext);

		// =============== Combine ===============
		ID3D11RenderTargetView* postFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, &postFXRTV, nullptr);

		variablePostFXTexture->SetResource(postFXSRV3.Get());
		variablePostFXTexture2->SetResource(postFXSRV1.Get());

		// **** Rendu de l’objet 
		combinePass->Apply(0, immediateContext);

		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		DXCreate::DetachTexture(variablePostFXTexture2);
		combinePass->Apply(0, immediateContext);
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