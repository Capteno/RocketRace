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
	NoParamPostFX::NoParamPostFX(const std::string& name) : fxName(name) {
		effect = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetEffect();
		pass = effect->GetTechniqueByIndex(0)->GetPassByIndex(0);
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>(fxName).GetInputLayout();
	}

	void NoParamPostFX::Draw()
	{
		ID3D11DeviceContext* ctx = device->GetImmediateContext();
		SetupRenderContext(ctx);

		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;
		variablePostFXTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pass->Apply(0, ctx);

		ctx->DrawIndexed(6, 0, 0);

		DXCreate::DetachTexture(variablePostFXTexture);
		pass->Apply(0, ctx);
	}
}