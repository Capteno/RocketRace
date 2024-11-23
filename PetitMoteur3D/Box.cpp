#include "stdafx.h"
#include "Box.h"

#include "LightManager.h"
#include "stdafx.h" 
#include "Sommet.h" 
#include "MoteurWindows.h" 
#include "resource.h" 
#include "util.h" 

namespace PM3D
{
	struct ShadersParams // toujours un multiple de 16 pour les constantes
	{
		XMMATRIX matWorldViewProj; // la matrice totale
		XMMATRIX matLightWorldViewProj; // la matrice totale
		XMMATRIX matWorld; // matrice de transformation dans le monde
		XMVECTOR vLumiere; // la position de la source d’éclairage (Point)
		XMVECTOR vCamera; // la position de la caméra
		XMVECTOR vAEcl; // la valeur ambiante de l’éclairage
		XMVECTOR vAMat; // la valeur ambiante du matériau
		XMVECTOR vDEcl; // la valeur diffuse de l’éclairage
		XMVECTOR vDMat; // la valeur diffuse du matériau
		XMVECTOR vSEcl; // la valeur spéculaire de l’éclairage
		XMVECTOR vSMat; // la valeur spéculaire du matériau
		float puissance; // la puissance de spécularité
		int bTex; // Texture ou materiau
		XMFLOAT2 remplissage; // Ne sert à rien, garanti le multiple de 16
	};

	struct ShadowMapShadersParams // toujours un multiple de 16 pour les constantes
	{
		XMMATRIX matLightWorldViewProj; // la matrice totale
	};

	Box::~Box()
	{
	}

	Box::Box(const float dx, const float dy, const float dz)
	{
		// Les points 
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx, dy, -dz),
		XMFLOAT3(dx, dy, -dz),
		XMFLOAT3(dx, -dy, -dz),
		XMFLOAT3(-dx, -dy, -dz),
		XMFLOAT3(-dx, dy, dz),
		XMFLOAT3(-dx, -dy, dz),
		XMFLOAT3(dx, -dy, dz),
		XMFLOAT3(dx, dy, dz)
		};

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		std::unique_ptr<Sommet[]> sommets(new Sommet[24]{
			// Le devant du bloc 
			Sommet(point[0], n0, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[1], n0, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[2], n0, XMFLOAT2(1.0f, 1.0f)),
			Sommet(point[3], n0, XMFLOAT2(0.0f, 1.0f)),
			// L’arrière du bloc 
			Sommet(point[4], n1, XMFLOAT2(0.0f, 1.0f)),
			Sommet(point[5], n1, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[6], n1, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[7], n1, XMFLOAT2(1.0f, 1.0f)),
			// Le dessous du bloc 
			Sommet(point[3], n2, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[2], n2, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[6], n2, XMFLOAT2(1.0f, 1.0f)),
			Sommet(point[5], n2, XMFLOAT2(0.0f, 1.0f)),
			// Le dessus du bloc 
			Sommet(point[0], n3, XMFLOAT2(0.0f, 1.0f)),
			Sommet(point[4], n3, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[7], n3, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[1], n3, XMFLOAT2(1.0f, 1.0f)),
			// La face gauche 
			Sommet(point[0], n4, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[3], n4, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[5], n4, XMFLOAT2(1.0f, 1.0f)),
			Sommet(point[4], n4, XMFLOAT2(0.0f, 1.0f)),
			// La face droite 
			Sommet(point[1], n5, XMFLOAT2(0.0f, 0.0f)),
			Sommet(point[7], n5, XMFLOAT2(1.0f, 0.0f)),
			Sommet(point[6], n5, XMFLOAT2(1.0f, 1.0f)),
			Sommet(point[2], n5, XMFLOAT2(0.0f, 1.0f))
			});

		uint16_t index_bloc[36] =
		{
			0,1,2, // devant 
			0,2,3, // devant 
			5,6,7, // arrière 
			5,7,4, // arrière 
			8,9,10, // dessous 
			8,10,11, // dessous 
			13,14,15, // dessus 
			13,15,12, // dessus 
			19,16,17, // gauche 
			19,17,18, // gauche 
			20,21,22, // droite 
			20,22,23 // droite 
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = static_cast<uint32_t>(sizeof(Sommet) * 24);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets.get();
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer),
			0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_bloc);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer),
			0);

		InitEffet();

		vertices = std::move(sommets);
		InitBoundingBox(24);
	}

	void Box::InitEffet()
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
		pD3DDevice->CreateBuffer(&bd, NULL, &pConstantBuffer);

		// ================== MINIPHONG ==================
		ID3DBlob* pFXBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"Shaders/MiniPhongOBJTempoSMPCF.fx", 0, 0, 0, "fx_5_0", 0, 0, &pFXBlob, 0), DXE_ERREURCREATION_FX);
		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob->GetBufferSize(), 0, pD3DDevice, &pEffet);
		pFXBlob->Release();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);


		// ================== SHADOW MAP ==================
		pFXBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"Shaders/ShadowMap.fx", 0, 0, 0, "fx_5_0", 0, 0, &pFXBlob, 0), DXE_ERREURCREATION_FX);
		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob->GetBufferSize(), 0, pD3DDevice, &pEffetSM);
		pFXBlob->Release();
		pTechniqueSM = pEffetSM->GetTechniqueByIndex(0);
		pPasseSM = pTechniqueSM->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet 
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = NULL;
		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout,
			Sommet::numElements,
			vsCodePtr,
			vsCodeLen,
			&pVertexLayout),
			DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void Box::Anime(float tempsEcoule)
	{

	}

	void Box::Draw()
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
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj();

		sp.matWorld					= XMMatrixTranspose(matWorld);
		sp.matWorldViewProj			= XMMatrixTranspose(matWorld * viewProj);
		sp.matLightWorldViewProj	= XMMatrixTranspose(matWorld * lightViewProj);

		sp.vLumiere					= INIT_POS_SUNLIGHT;
		sp.vCamera					= CameraManager::GetInstance().GetCurrentCamera()->GetPosition();
		sp.vAEcl					= INIT_VALUE_AMBIENT;
		sp.vDEcl					= INIT_VALUE_DIFFUSE;
		sp.vSEcl					= INIT_VALUE_SPECULAR;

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

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffet->GetVariableByName("ShadowMap")->AsShaderResource();
		variableTextureSM->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV());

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

		if (CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // si l'objet est dans le frustrum, on le dessine 
			pImmediateContext->DrawIndexed(36, 0, 0);

		variableTextureSM->SetResource(nullptr);
		pPasse->Apply(0, pImmediateContext);
	}

	void Box::DrawShadowMap()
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
		ShadowMapShadersParams sp;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj();

		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// **** Rendu de l’objet 
		pPasseSM->Apply(0, pImmediateContext);
		//if (CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // si l'objet est dans le frustrum, on le dessine 
			pImmediateContext->DrawIndexed(36, 0, 0);
	}

	void Box::SetTexture(Texture* pTexture)
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}
