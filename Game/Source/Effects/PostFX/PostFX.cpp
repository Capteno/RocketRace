#include "stdafx.h"
#include "Effects/PostFX/PostFX.h"

#include "Core/WindowsEngine.h"
#include "Effects/Shader.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"

namespace RocketRace
{
	PostFX::PostFX() : device(WindowsEngine::GetInstance().GetDevice())
	{
	}

	void PostFX::LoadEffect(const std::string& name)
	{
		effect = ShaderManager::GetInstance().GetShader<Vertex>(name).GetEffect();
		sourceTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		sourceTexture2 = effect->GetVariableByName("textureEntree2")->AsShaderResource();
	}

	void PostFX::DrawPass(ID3DX11EffectPass* fxPass, ID3D11RenderTargetView* target,
		ID3D11ShaderResourceView* source, ID3D11ShaderResourceView* source2)
	{
		ID3D11DeviceContext* ctx = device->GetImmediateContext();

		// Pas de vertex buffer : FullscreenVS (PostFX.fxh) génère le triangle à partir de SV_VertexID
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		ctx->IASetInputLayout(nullptr);
		ctx->OMSetRenderTargets(1, &target, nullptr);

		sourceTexture->SetResource(source);
		if (source2) sourceTexture2->SetResource(source2);

		fxPass->Apply(0, ctx);
		ctx->Draw(3, 0);

		// Détacher les entrées : une passe suivante peut écrire dans ces textures
		DXCreate::DetachTexture(sourceTexture);
		if (source2) DXCreate::DetachTexture(sourceTexture2);
		fxPass->Apply(0, ctx);
	}
}