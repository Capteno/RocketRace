#include "stdafx.h"
#include "MeshObject/MeshObject.h"

#include "Core/WindowsEngine.h"
#include "Light/LightManager.h"
#include "Light/TypeLight.h"
#include "MeshObject/Vertex.h"
#include "Resources/Loader.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>
#include <vector>

using namespace DirectX;

namespace RocketRace
{
	MeshObject::MeshObject(const ILoader& loader)
	{
		// Placer l'objet sur la carte graphique
		TransferObject(loader);

		// Initialisation de l'effet
		InitEffect();
	}

	MeshObject::~MeshObject()
	{
	}

	void MeshObject::TransferObject(const ILoader& loader)
	{
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();
		// 1. SOMMETS a) Créations des sommets dans un tableau temporaire
		{
			const size_t vertexCount = loader.GetVertexCount();
			std::vector<Vertex> ts(vertexCount);
			for (size_t i = 0; i < vertexCount; ++i)
			{
				ts[i].SetPosition(loader.GetPosition(i));
				ts[i].SetNormal(loader.GetNormal(i));
				ts[i].SetTexCoord(loader.GetTexCoord(i));
			}

			Vertex cs1 = ts[0];
			Vertex cs2 = ts[1];
			Vertex cs3 = ts[2];
			// 1. SOMMETS b) Création du vertex buffer et copie des sommets
			D3D11_BUFFER_DESC bd;
			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_IMMUTABLE;
			bd.ByteWidth = static_cast<UINT>(sizeof(Vertex) * vertexCount);	// D3D11 attend un UINT
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = 0;
			D3D11_SUBRESOURCE_DATA InitData;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = ts.data();
			pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);

			vertices = std::move(ts);
			InitBoundingBox(vertexCount);
			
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
				loader.GetIndexCount());
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = 0;
			D3D11_SUBRESOURCE_DATA InitData;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = loader.GetIndexData();
			pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONINDEXBUFFER);
		}
		// 3. Les sous-objets
		SubmeshCount = loader.GetSubsetCount();
		// Début de chaque sous-objet et un pour la fin
		SubsetIndex.reserve(SubmeshCount);
		loader.CopySubsetIndex(SubsetIndex);
		// 4. MATERIAUX
		// 4a) Créer un matériau de défaut en index 0
		// Vous pourriez changer les valeurs, j’ai conservé
		// celles du constructeur
		Material.reserve(loader.GetMaterialCount() + 1);
		Material.emplace_back(CMaterial());
		// 4b) Copie des matériaux dans la version locale
		for (int32_t i = 0; i < loader.GetMaterialCount(); ++i)
		{
			CMaterial mat;
			loader.GetMaterial(i, mat.TextureFileName,
				mat.MaterialName,
				mat.Ambient,
				mat.Diffuse,
				mat.Specular,
				mat.Power);
			Material.push_back(mat);
		}

		// 4c) Trouver l’index du materiau pour chaque sous-ensemble
		SubsetMaterialIndex.reserve(loader.GetSubsetCount());
		for (int32_t i = 0; i < loader.GetSubsetCount(); ++i)
		{
			int32_t index;
			for (index = 0; index < Material.size(); ++index)
			{
				if (Material[index].MaterialName == loader.GetMaterialName(i))
					break;
			}
			if (index >= Material.size()) index = 0; // valeur de défaut
			SubsetMaterialIndex.push_back(index);
		}
		// 4d) Chargement des textures
		
		for (uint32_t i = 0; i < Material.size(); ++i)
		{
			if (Material[i].TextureFileName.length() > 0)
			{
				const std::wstring ws(Material[i].TextureFileName.begin(),
					Material[i].TextureFileName.end());
				Material[i].pTextureD3D = TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
			}
		}
	}

	void MeshObject::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // si l'objet est dans le frustrum, on le dessine 
		{
			return;
		}

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
		// Initialiser et sélectionner les « constantes » de l’effet
		ShadersParams sp;
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		sp.matWorldViewProj			= XMMatrixTranspose(matWorld * viewProj);
		sp.matWorld					= XMMatrixTranspose(matWorld);

		sp.vCamera					= CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, matWorld);

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffect->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(WindowsEngine::GetInstance().GetDevice()->GetShadowMapsSRV());
		
		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < SubmeshCount; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				sp.vAMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Ambient);
				sp.vDMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Diffuse);
				sp.vSMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Specular);
				sp.power = Material[SubsetMaterialIndex[i]].Power;

				// Activation de la texture ou non
				if (Material[SubsetMaterialIndex[i]].pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();

					variableTexture->SetResource(Material[SubsetMaterialIndex[i]].pTextureD3D);
					sp.bTex = 1;
				}
				else
				{
					sp.bTex = 0;
				}

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer.Get());
				pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				// IMPORTANT pour ajuster les param.
				pPass->Apply(0, pImmediateContext);

				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);
			}
		}

		DetachTexture(variableTextureSM);
		pPass->Apply(0, pImmediateContext);

	}

	void MeshObject::DrawShadowMap(STypeLight::Enum typeLight)
	{
		if (!LightManager::GetInstance().IsObjectInFrustrum(GetBoundingBox(), typeLight) ||
			!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) {
			return;
		}

		const bool isSpot = LightManager::GetInstance().GetLightParams(typeLight).isSpot;
		const bool isProj = LightManager::GetInstance().GetLightParams(typeLight).isProj;

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Initialiser et sélectionner les « constantes » de l’effet
		ShadowMapShadersParams sp;
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(typeLight);

		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		// Nous n’avons qu’un seul CBuffer
		ID3DX11EffectConstantBuffer* pCB = pEffectSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffectSM->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(LightManager::GetInstance().GetMask(typeLight));

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < SubmeshCount; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];

			if (indexDrawAmount)
			{
				// IMPORTANT pour ajuster les param.
				if (isSpot)
					pPassSMSpot->Apply(0, pImmediateContext);
				else if (isProj)
					pPassSMProj->Apply(0, pImmediateContext);
				else
					pPassSM->Apply(0, pImmediateContext);
				
				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0); // si c'est pas dans le frustrum, on draw pas
			}
		}
	}
}