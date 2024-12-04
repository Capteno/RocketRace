#include "stdafx.h"
#include "MoteurWindows.h" 

#include "Bloom.h"



namespace PM3D
{
	void Bloom::InitEffet()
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
		DXEssayer(pD3DDevice->CreateBuffer(&bd, nullptr, &pConstantBuffer));

		// ================== Shader ==================
		pEffet = ShaderManager::GetInstance().GetShader("Bloom")->GetEffet();
		
		extractPass = pEffet->GetTechniqueByName("BloomEffect")->GetPassByName("ExtractBrightAreas");
		blurHPass = pEffet->GetTechniqueByName("BloomEffect")->GetPassByName("BlurHorizontal");
		blurVPass = pEffet->GetTechniqueByName("BloomEffect")->GetPassByName("BlurVertical");
		combinePass = pEffet->GetTechniqueByName("BloomEffect")->GetPassByName("Combine");


		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		extractPass->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = nullptr;
		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout, Sommet::numElements, vsCodePtr, vsCodeLen, &pVertexLayout), DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}


	void Bloom::UpdateSize()
	{
		DXRelacher(pPostFXTexture1);
		DXRelacher(pPostFXRTV1);
		DXRelacher(pPostFXSRV1);

		DXRelacher(pPostFXTexture2);
		DXRelacher(pPostFXRTV2);
		DXRelacher(pPostFXSRV2);

		int width = pDispositif->GetLargeur();
		int height = pDispositif->GetHauteur();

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

		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		DXEssayer(pD3DDevice->CreateTexture2D(&postFXDesc, nullptr, &pPostFXTexture1), DXE_ERREURCREATIONTEXTURE);
		DXEssayer(pD3DDevice->CreateRenderTargetView(pPostFXTexture1, &descPostFXRTV, &pPostFXRTV1), DXE_ERREURCREATIONRENDERTARGET);
		DXEssayer(pD3DDevice->CreateShaderResourceView(pPostFXTexture1, &srvDesc, &pPostFXSRV1), DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		DXEssayer(pD3DDevice->CreateTexture2D(&postFXDesc, nullptr, &pPostFXTexture2), DXE_ERREURCREATIONTEXTURE);
		DXEssayer(pD3DDevice->CreateRenderTargetView(pPostFXTexture2, &descPostFXRTV, &pPostFXRTV2), DXE_ERREURCREATIONRENDERTARGET);
		DXEssayer(pD3DDevice->CreateShaderResourceView(pPostFXTexture2, &srvDesc, &pPostFXSRV2), DXE_ERREURCREATIONSHADERRESOURCEVIEW);
	}

	void Bloom::Draw()
	{
		ID3DX11EffectSamplerVariable* variableSampler;
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture;
		ID3DX11EffectShaderResourceVariable* variablePostFXTexture2;

		UpdateSize();

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		SetupRenderContext(pImmediateContext);



		// =============== Extraction des zones lumineuses ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV1, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV1, nullptr);
		


		// Le constant buffer
		PostFXParams sp;
		sp.BloomIntensity = bloomIntensity;
		sp.BlurRadius = blurRadius;

		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);
		
		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		// **** Rendu de l’objet 
		extractPass->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		variablePostFXTexture->SetResource(nullptr);
		extractPass->Apply(0, pImmediateContext);



		// =============== Flou horizontal ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV2, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV2, nullptr);

		// Le sampler state 
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(pPostFXSRV1);

		// **** Rendu de l’objet 
		blurHPass->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		variablePostFXTexture->SetResource(nullptr);
		blurHPass->Apply(0, pImmediateContext);


		// =============== Flou vertical ===============
		pImmediateContext->ClearRenderTargetView(pPostFXRTV1, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV1, nullptr);

		// Le sampler state 
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(pPostFXSRV2);

		// **** Rendu de l’objet 
		blurVPass->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		variablePostFXTexture->SetResource(nullptr);
		blurVPass->Apply(0, pImmediateContext);



		// =============== Combinaison ===============
		ID3D11RenderTargetView* pPostFXRTV = PostFXManager::GetInstance().GetCurrentRTV();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pPostFXRTV, COULEUR);
		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);

		// Le sampler state 
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		variablePostFXTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
		variablePostFXTexture->SetResource(PostFXManager::GetInstance().GetCurrentSRV());

		variablePostFXTexture2 = pEffet->GetVariableByName("textureEntree2")->AsShaderResource();
		variablePostFXTexture2->SetResource(pPostFXSRV1);

		// **** Rendu de l’objet 
		combinePass->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(6, 0, 0);

		variablePostFXTexture->SetResource(nullptr);
		variablePostFXTexture2->SetResource(nullptr);
		combinePass->Apply(0, pImmediateContext);

	}
}