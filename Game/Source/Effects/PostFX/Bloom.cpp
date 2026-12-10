#include "stdafx.h"
#include "Effects/PostFX/Bloom.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	void Bloom::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(device->GetD3DDevice());

		// ================== Shader ==================
		effect = ShaderManager::GetInstance().GetShader<Vertex>("Bloom").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("Bloom").GetInputLayout();
		
		extractPass = effect->GetTechniqueByName("BloomEffect")->GetPassByName("ExtractBrightAreas");
		blurHPass = effect->GetTechniqueByName("BloomEffect")->GetPassByName("BlurHorizontal");
		blurVPass = effect->GetTechniqueByName("BloomEffect")->GetPassByName("BlurVertical");
		combinePass = effect->GetTechniqueByName("BloomEffect")->GetPassByName("Combine");

		UpdateSize();
	}

	void Bloom::UpdateSize()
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
	}

	void Bloom::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture2 = effect->GetVariableByName("textureEntree2")->AsShaderResource();

		// Obtenir le contexte 
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		SetupRenderContext(immediateContext);

		// Le sampler state  
		variableSampler->SetSampler(0, device->GetSamplerState());

		// Le constant buffer
		PostFXParams sp;
		sp.bloomIntensityHL = bloomIntensityHL;
		sp.bloomIntensityRL = bloomIntensityRL;
		sp.blurRadius = blurRadius;

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());
		immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// =============== Extraction des zones lumineuses ===============
		immediateContext->ClearRenderTargetView(postFXRTV1.Get(), CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, postFXRTV1.GetAddressOf(), nullptr);
		
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		extractPass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		extractPass->Apply(0, immediateContext);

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
		immediateContext->ClearRenderTargetView(postFXRTV1.Get(), CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, postFXRTV1.GetAddressOf(), nullptr);

		variablePostFXTexture->SetResource(postFXSRV2.Get());

		// **** Rendu de l’objet 
		blurVPass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		blurVPass->Apply(0, immediateContext);

		// =============== Combinaison ===============
		ID3D11RenderTargetView* postFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		// On efface la surface de rendu 
		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, &postFXRTV, nullptr);

		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());
		variablePostFXTexture2->SetResource(postFXSRV1.Get());

		// **** Rendu de l’objet 
		combinePass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		DXCreate::DetachTexture(variablePostFXTexture2);
		combinePass->Apply(0, immediateContext);

	}
}