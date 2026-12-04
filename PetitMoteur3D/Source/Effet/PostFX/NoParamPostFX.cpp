#include "stdafx.h"
#include "Effet/PostFX/NoParamPostFX.h"

#include "Effet/PostFX/PostFXManager.h"
#include "Effet/Shader.h"
#include "Effet/ShaderManager.h"
#include "MeshObject/Sommet.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

namespace PM3D
{
	void NoParamPostFX::InitEffet()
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
		pEffet = ShaderManager::GetInstance().GetShader(fxName).GetEffet();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);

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
	void NoParamPostFX::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		SetupRenderContext(pImmediateContext);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;
		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(6, 0, 0);

		DetachTexture(variablePostFXTexture);
		pPasse->Apply(0, pImmediateContext);
	}
}