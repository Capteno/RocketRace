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
		constantBuffer = DXCreate::CreateConstantBuffer<PostFXParams>(device->GetD3DDevice());

		// ================== Shader ==================
		effect = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetInputLayout();

		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
	}
	void NoParamPostFX::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		SetupRenderContext(immediateContext);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;
		variablePostFXTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pass->Apply(0, immediateContext);

		immediateContext->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		pass->Apply(0, immediateContext);
	}
}