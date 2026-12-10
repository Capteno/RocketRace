#include "stdafx.h"
#include "Effects/PostFX/FXAA.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	void FXAA::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(device->GetD3DDevice());

		// ================== Shader ==================
		effect = ShaderManager::GetInstance().GetShader<Vertex>("FXAA").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("FXAA").GetInputLayout();
		blurPass = effect->GetTechniqueByName("FXAAEffect")->GetPassByName("Blur");
	}

	void FXAA::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler;
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;

		// Obtenir le contexte 
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		SetupRenderContext(immediateContext);

		// =============== Combinaison ===============
		ID3D11RenderTargetView* postFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		// On efface la surface de rendu 
		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);
		immediateContext->OMSetRenderTargets(1, &postFXRTV, nullptr);

		// Le constant buffer
		PostFXParams sp;
		sp.contrastTreshold = contrastThreshold;
		sp.relativeThreshold = relativeThreshold;
		sp.subpixelBlending = subpixelBlending;

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());
		immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());

		variablePostFXTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		blurPass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		blurPass->Apply(0, immediateContext);
	}
}