#include "stdafx.h"
#include "QuadMesh.h"

#include "LightManager.h"
#include "stdafx.h" 
#include "Sommet.h" 
#include "MoteurWindows.h" 
#include "resource.h" 
#include "util.h" 

namespace PM3D
{
	QuadMesh::~QuadMesh()
	{
	}

	QuadMesh::QuadMesh(const float dx, const float dy, const float dz)
	{
		// Les points 
		XMFLOAT3 point[4] =
		{
		XMFLOAT3(-1, 1, 0),		// haut gauche
		XMFLOAT3(1, 1, -dz),	// haut droite
		XMFLOAT3(1, -1, -dz),	// bas droite
		XMFLOAT3(-1, -1, -dz),	// bas gauche
		};

		// Calculer les normales 
		XMFLOAT3 n(0.0f, 0.0f, 0.0f);

		std::unique_ptr<Sommet[]> sommets(new Sommet[4]{
			// Le devant du bloc 
			Sommet(point[0], n, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[1], n, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[2], n, XMFLOAT2(1.0f, 1.0f)),
			Sommet(point[3], n, XMFLOAT2(0.0f, 1.0f)),
			});

		uint16_t index_bloc[36] =
		{
			0,1,2,
			0,2,3
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = static_cast<uint32_t>(sizeof(Sommet) * 4);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets.get();
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer), 0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_bloc);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer), 0);

		InitEffet();

		vertices = std::move(sommets);
	}

	void QuadMesh::InitEffet()
	{
		// Compilation et chargement du vertex shader
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		// Création d’un tampon pour les constantes du VS
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, nullptr, &pConstantBuffer));

		// ================== Shader ==================
		ID3DBlob* pFXBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"Shaders/PostEffect.fx", 0, 0, 0, "fx_5_0", 0, 0, &pFXBlob, 0), DXE_ERREURCREATION_FX);
		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob->GetBufferSize(), 0, pD3DDevice, &pEffet);
		pFXBlob->Release();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex, &effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = nullptr;
		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout, Sommet::numElements, vsCodePtr, vsCodeLen, &pVertexLayout), DXE_CREATIONLAYOUT);


		CreateSamplerState();
	}

	void QuadMesh::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();

		// Choisir la topologie des primitives 
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		const UINT stride = sizeof(Sommet);
		const UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();
		XMMATRIX lightSunViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::SUN);
		XMMATRIX lightMoonViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::MOON);

		sp.matWorld					= XMMatrixTranspose(matWorld);
		sp.matWorldViewProj			= XMMatrixTranspose(matWorld * viewProj);
		sp.matSunWorldViewProj		= XMMatrixTranspose(matWorld * lightSunViewProj);
		sp.matMoonWorldViewProj		= XMMatrixTranspose(matWorld * lightMoonViewProj);

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		sp.vLumiere					= INIT_POS_SUNLIGHT;
		sp.vAEcl					= INIT_SUN_AMBIENT;
		sp.vDEcl					= INIT_SUN_DIFFUSE;
		sp.vSEcl					= INIT_SUN_SPECULAR;

		sp.vLumiere2				= INIT_POS_MOONLIGHT;
		sp.vAEcl2					= INIT_MOON_AMBIENT;
		sp.vDEcl2					= INIT_MOON_DIFFUSE;
		sp.vSEcl2					= INIT_MOON_SPECULAR;

		sp.vAMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vSMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);

		sp.puissance				= 1.0f;
		sp.bTex						= (!pTextureD3D) ? 0 : 1;

		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		if (sp.bTex == 1) {
			// Activation de la texture 
			ID3DX11EffectShaderResourceVariable* variableTexture;
			variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
			variableTexture->SetResource(pTextureD3D);
		}

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);

		pImmediateContext->DrawIndexed(36, 0, 0);

		/*variableTextureSMMoon->SetResource(nullptr);
		variableTextureSMSun->SetResource(nullptr);
		pPasse->Apply(0, pImmediateContext);*/
	}

	void QuadMesh::SetTexture(Texture* pTexture)
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}
