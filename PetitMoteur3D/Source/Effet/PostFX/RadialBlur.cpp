#include "stdafx.h"
#include "Effet/PostFX/RadialBlur.h"

#include "Effet/PostFX/PostFXManager.h"
#include "Effet/Shader.h"
#include "Effet/ShaderManager.h"
#include "MeshObject/Sommet.h"
#include "Utils/Constantes.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace PM3D
{
	void RadialBlur::InitEffet()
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
		pEffet = ShaderManager::GetInstance().GetShader("RadialBlur").GetEffet();
		pPasse = pEffet->GetTechniqueByName("RadialBlur")->GetPassByName("RadialBlur");
		
		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, Sommet::layout, Sommet::numElements, vsCodePtr, vsCodeLen, DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void RadialBlur::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler;
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		SetupRenderContext(pImmediateContext);

		// =============== Combinaison ===============
		ID3D11RenderTargetView* pPostFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pPostFXRTV, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);

		// Le constant buffer
		PostFXParams sp;
		sp.blurLevel = blurLevel;

		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		pPasse->Apply(0, pImmediateContext);
	}
}