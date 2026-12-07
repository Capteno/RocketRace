#include "stdafx.h"
#include "Effects/PostFX/RadialBlur.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	void RadialBlur::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(pDevice->GetD3DDevice());

		// ================== Shader ==================
		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("RadialBlur").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("RadialBlur").GetInputLayout();

		pPass = pEffect->GetTechniqueByName("RadialBlur")->GetPassByName("RadialBlur");
	}

	void RadialBlur::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler;
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		SetupRenderContext(pImmediateContext);

		// =============== Combinaison ===============
		ID3D11RenderTargetView* pPostFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pPostFXRTV, CLEAR_COLOR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);

		// Le constant buffer
		PostFXParams sp;
		sp.blurLevel = blurLevel;

		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		variablePostFXTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pPass->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		pPass->Apply(0, pImmediateContext);
	}
}