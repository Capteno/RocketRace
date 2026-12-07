#include "stdafx.h"
#include "Effects/PostFX/NoParamPostFX.h"

#include "Effects/PostFX/PostFXManager.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	void NoParamPostFX::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(pDevice->GetD3DDevice());

		// ================== Shader ==================
		pEffect = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetInputLayout();

		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);
	}
	void NoParamPostFX::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		SetupRenderContext(pImmediateContext);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;
		variablePostFXTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pPass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		pPass->Apply(0, pImmediateContext);
	}
}