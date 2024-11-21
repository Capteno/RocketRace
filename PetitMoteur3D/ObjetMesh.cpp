#include "stdafx.h"
#include <string>
#include "ObjetMesh.h"
#include "moteurWindows.h"
#include "util.h"
#include "resource.h"
#include "Constantes.h"
#include "Sommet.h"
#include "LightManager.h"

namespace PM3D
{
	// Definir l’organisation de notre sommet
	/*D3D11_INPUT_ELEMENT_DESC Sommet::layout[] =
	{
	 { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D11_INPUT_PER_VERTEX_DATA, 0 },
	 { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
	D3D11_INPUT_PER_VERTEX_DATA, 0 },
	 { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24,
	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};

	UINT Sommet::numElements;*/


	ObjetMesh::ObjetMesh(const IChargeur& chargeur, DispositifD3D11* _pDispositif)
		: pDispositif(_pDispositif) // prendre en note le dispositif
	{
		// Placer l'objet sur la carte graphique
		TransfertObjet(chargeur);

		// Initialisation de l'effet
		InitEffet();
		InitEffetShadowMap();
	}

	ObjetMesh::~ObjetMesh()
	{
		DXRelacher(pConstantBuffer);
		DXRelacher(pSampleState);
		DXRelacher(pEffet);
		DXRelacher(pVertexLayout);
		DXRelacher(pIndexBuffer);
		DXRelacher(pVertexBuffer);
		
		/*DXRelacher(pTechnique);
		DXRelacher(pPasse);*/
	}

	void ObjetMesh::TransfertObjet(const IChargeur& chargeur)
	{
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();
		// 1. SOMMETS a) Créations des sommets dans un tableau temporaire
		{
			const size_t nombreSommets = chargeur.GetNombreSommets();
			std::unique_ptr<Sommet[]> ts(new Sommet[nombreSommets]);
			for (uint32_t i = 0; i < nombreSommets; ++i)
			{
				ts[i].SetPosition(chargeur.GetPosition(i));
				ts[i].SetNormal(chargeur.GetNormale(i));
				ts[i].SetCoordTex(chargeur.GetCoordTex(i));
			}

			Sommet cs1 = ts[0];
			Sommet cs2 = ts[1];
			Sommet cs3 = ts[2];
			// 1. SOMMETS b) Création du vertex buffer et copie des sommets
			D3D11_BUFFER_DESC bd;
			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_IMMUTABLE;
			bd.ByteWidth = static_cast<uint32_t>(sizeof(Sommet) *
				nombreSommets);
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = 0;
			D3D11_SUBRESOURCE_DATA InitData;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = ts.get();
			pVertexBuffer = nullptr;
			DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer),
				DXE_CREATIONVERTEXBUFFER);

			vertices = std::move(ts);
			InitBoundingBox(nombreSommets);
			
		}
		// 2. INDEX - Création de l’index buffer et copie des indices
		// Les indices étant habituellement des entiers, j’ai
		// pris directement ceux du chargeur, mais attention au
		// format si vous avez autre chose que DXGI_FORMAT_R32_UINT
		{
			D3D11_BUFFER_DESC bd;
			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_IMMUTABLE;
			bd.ByteWidth = static_cast<uint32_t>(sizeof(uint32_t) *
				chargeur.GetNombreIndex());
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = 0;
			D3D11_SUBRESOURCE_DATA InitData;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = chargeur.GetIndexData();
			pIndexBuffer = nullptr;
			DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer),
				DXE_CREATIONINDEXBUFFER);
		}
		// 3. Les sous-objets
		NombreSubmesh = chargeur.GetNombreSubset();
		// Début de chaque sous-objet et un pour la fin
		SubsetIndex.reserve(NombreSubmesh);
		chargeur.CopieSubsetIndex(SubsetIndex);
		// 4. MATERIAUX
		// 4a) Créer un matériau de défaut en index 0
		// Vous pourriez changer les valeurs, j’ai conservé
		// celles du constructeur
		Material.reserve(chargeur.GetNombreMaterial() + 1);
		Material.emplace_back(CMaterial());
		// 4b) Copie des matériaux dans la version locale
		for (int32_t i = 0; i < chargeur.GetNombreMaterial(); ++i)
		{
			CMaterial mat;
			chargeur.GetMaterial(i, mat.NomFichierTexture,
				mat.NomMateriau,
				mat.Ambient,
				mat.Diffuse,
				mat.Specular,
				mat.Puissance);
			Material.push_back(mat);
		}

		// 4c) Trouver l’index du materiau pour chaque sous-ensemble
		SubsetMaterialIndex.reserve(chargeur.GetNombreSubset());
		for (int32_t i = 0; i < chargeur.GetNombreSubset(); ++i)
		{
			int32_t index;
			for (index = 0; index < Material.size(); ++index)
			{
				if (Material[index].NomMateriau == chargeur.GetMaterialName(i))
					break;
			}
			if (index >= Material.size()) index = 0; // valeur de défaut
			SubsetMaterialIndex.push_back(index);
		}
		// 4d) Chargement des textures
		
		for (uint32_t i = 0; i < Material.size(); ++i)
		{
			if (Material[i].NomFichierTexture.length() > 0)
			{
				const std::wstring ws(Material[i].NomFichierTexture.begin(),
					Material[i].NomFichierTexture.end());
				Material[i].pTextureD3D = TextureManager::GetInstance().GetNewTexture(ws.c_str(),
					pDispositif)->GetD3DTexture();
			}
		}
	}


	void ObjetMesh::InitEffet()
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
		// Pour l’effet
		ID3DBlob* pFXBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"Shaders/MiniPhongOBJTempoSMPCF.fx", 0, 0, 0,
			"fx_5_0", 0, 0, &pFXBlob, 0),
			DXE_ERREURCREATION_FX);
		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob -> GetBufferSize(), 0, pD3DDevice, &pEffet);
			pFXBlob->Release();
			pTechnique = pEffet->GetTechniqueByIndex(0);
			pPasse = pTechnique->GetPassByIndex(0);
			// Créer l’organisation des sommets pour le VS de notre effet
			D3DX11_PASS_SHADER_DESC effectVSDesc;
			pPasse->GetVertexShaderDesc(&effectVSDesc);
			D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
			effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
				&effectVSDesc2);
			const void* vsCodePtr = effectVSDesc2.pBytecode;
			const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
			pVertexLayout = nullptr;
			//Sommet::numElements = ARRAYSIZE(Sommet::layout);
			DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout,
				Sommet::numElements,
				vsCodePtr,
				vsCodeLen,
				&pVertexLayout),
				DXE_CREATIONLAYOUT);

			// Initialisation des paramètres de sampling de la texture
			D3D11_SAMPLER_DESC samplerDesc;
			samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
			samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.MipLODBias = 0.0f;
			samplerDesc.MaxAnisotropy = 4;
			samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
			samplerDesc.BorderColor[0] = 0;
			samplerDesc.BorderColor[1] = 0;
			samplerDesc.BorderColor[2] = 0;
			samplerDesc.BorderColor[3] = 0;
			samplerDesc.MinLOD = 0;
			samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
			// Création de l’état de sampling
			pD3DDevice->CreateSamplerState(&samplerDesc, &pSampleState);
	}

	void ObjetMesh::InitEffetShadowMap()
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
		DXEssayer(pD3DDevice->CreateBuffer(&bd, nullptr, &pConstantBufferSM));
		// Pour l’effet
		ID3DBlob* pFXBlob = nullptr;
		DXEssayer(D3DCompileFromFile(L"Shaders/ShadowMap.fx", 0, 0, 0,
			"fx_5_0", 0, 0, &pFXBlob, 0),
			DXE_ERREURCREATION_FX);
		D3DX11CreateEffectFromMemory(pFXBlob->GetBufferPointer(), pFXBlob->GetBufferSize(), 0, pD3DDevice, &pEffetSM);
		pFXBlob->Release();
		pTechniqueSM = pEffetSM->GetTechniqueByIndex(0);
		pPasseSM = pTechniqueSM->GetPassByIndex(0);
		// Créer l’organisation des sommets pour le VS de notre effet
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasseSM->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		const uint32_t vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayoutSM = nullptr;
		//Sommet::numElements = ARRAYSIZE(Sommet::layout);
		DXEssayer(pD3DDevice->CreateInputLayout(Sommet::layout,
			Sommet::numElements,
			vsCodePtr,
			vsCodeLen,
			&pVertexLayoutSM),
			DXE_CREATIONLAYOUT);
	}

	void ObjetMesh::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Sommet);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);
		// Initialiser et sélectionner les « constantes » de l’effet
		ShadersParams sp;
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj();

		sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);
		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);
		sp.matWorld = XMMatrixTranspose(matWorld);

		sp.vLumiere = XMVectorSet(INIT_X_POS_SUNLIGHT, INIT_Y_POS_SUNLIGHT, INIT_Z_POS_SUNLIGHT, INIT_W_POS_SUNLIGHT);
		sp.vCamera	= XMVectorSet(INIT_X_POS_CAM, INIT_Y_POS_CAM, INIT_Z_POS_CAM, INIT_W_POS_CAM);
		sp.vAEcl	= XMVectorSet(INIT_X_VALUE_AMBIENT, INIT_Y_VALUE_AMBIENT, INIT_Z_VALUE_AMBIENT, INIT_W_VALUE_AMBIENT);
		sp.vDEcl	= XMVectorSet(INIT_X_VALUE_DIFFUSE, INIT_Y_VALUE_DIFFUSE, INIT_Z_VALUE_DIFFUSE, INIT_W_VALUE_DIFFUSE);
		sp.vSEcl	= XMVectorSet(INIT_X_VALUE_SPECULAR, INIT_Y_VALUE_SPECULAR, INIT_Z_VALUE_SPECULAR, INIT_W_VALUE_SPECULAR);
		
		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		ID3DX11EffectShaderResourceVariable* variableTextureM;
		variableTextureM = pEffet->GetVariableByName("ShadowMap")->AsShaderResource();
		variableTextureM->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV());
		
		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < NombreSubmesh; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				sp.vAMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Ambient);
				sp.vDMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Diffuse);
				sp.vSMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Specular);
				sp.puissance = Material[SubsetMaterialIndex[i]].Puissance;
				// Activation de la texture ou non
				if (Material[SubsetMaterialIndex[i]].pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture =
						pEffet->GetVariableByName("textureEntree")->AsShaderResource();

					variableTexture->SetResource(Material[SubsetMaterialIndex[i]].pTextureD3D);
					sp.bTex = 1;
				}
				else
				{
					sp.bTex = 0;
				}
				// IMPORTANT pour ajuster les param.
				pPasse->Apply(0, pImmediateContext);

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer);
				pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

				if (CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) { pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0); } // si c'est pas dans le frustrum, on draw pas
			}
		}
	}

	void ObjetMesh::DrawShadowMap()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayoutSM);
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Sommet);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);
		// Initialiser et sélectionner les « constantes » de l’effet
		ShadowMapShadersParams sp;
		XMMATRIX viewProj = LightManager::GetInstance().GetMatLightViewProj();

		sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < NombreSubmesh; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				// IMPORTANT pour ajuster les param.
				pPasseSM->Apply(0, pImmediateContext);

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBufferSM);
				pImmediateContext->UpdateSubresource(pConstantBufferSM, 0, nullptr, &sp, 0, 0);

				if (CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) { pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0); } // si c'est pas dans le frustrum, on draw pas
			}
		}
	}

	void ObjetMesh::Anime(float tempsEcoule)
	{
	}

}