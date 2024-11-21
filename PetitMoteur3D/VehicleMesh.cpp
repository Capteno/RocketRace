#include "stdafx.h"
#include "VehicleMesh.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include "TextureManager.h"
#include "LightManager.h"
#include "Resource.h"

namespace PM3D
{

	VehicleMesh::VehicleMesh(const IChargeur& chargeur, DispositifD3D11* _pDispositif)
	{
		// Initialisation des variables
		pDispositif = _pDispositif;
		// Placer l'objet sur la carte graphique
		TransfertObjet(chargeur);
		// Initialisation de l'effet
		InitEffet();
		InitEffetShadowMap();
	}


	void VehicleMesh::TransfertObjet(const IChargeur& chargeur)
	{
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		posWheelFrontLeft = chargeur.GetPosition(2);
		posWheelFrontRight = chargeur.GetPosition(5312);
		posWheelBackLeft = chargeur.GetPosition(842);
		posWheelBackRight = chargeur.GetPosition(6152);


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




	void VehicleMesh::Draw()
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
		sp.vCamera = XMVectorSet(INIT_X_POS_CAM, INIT_Y_POS_CAM, INIT_Z_POS_CAM, INIT_W_POS_CAM);
		sp.vAEcl = XMVectorSet(INIT_X_VALUE_AMBIENT, INIT_Y_VALUE_AMBIENT, INIT_Z_VALUE_AMBIENT, INIT_W_VALUE_AMBIENT);
		sp.vDEcl = XMVectorSet(INIT_X_VALUE_DIFFUSE, INIT_Y_VALUE_DIFFUSE, INIT_Z_VALUE_DIFFUSE, INIT_W_VALUE_DIFFUSE);
		sp.vSEcl = XMVectorSet(INIT_X_VALUE_SPECULAR, INIT_Y_VALUE_SPECULAR, INIT_Z_VALUE_SPECULAR, INIT_W_VALUE_SPECULAR);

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
				
				if (i == 0 || i == 1 || i == 2) {
					XMMATRIX frontWheelsRotation = VehicleManager::GetInstance().GetFrontLeftWheelRotation();
					XMMATRIX matTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
					XMMATRIX matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
					XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matWorld;
					sp.matWorld = XMMatrixTranspose(matWorldTemp);
					sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);
				}
				else if (i == 3 || i == 4 || i == 5) {
					XMMATRIX frontWheelsRotation = VehicleManager::GetInstance().GetBackLeftWheelRotation();
					XMMATRIX matTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
					XMMATRIX matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
					XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matWorld;
					sp.matWorld = XMMatrixTranspose(matWorldTemp);
					sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);
				}
				else if (i == 14 || i == 15 || i == 16) {
					XMMATRIX frontWheelsRotation = VehicleManager::GetInstance().GetFrontRightWheelRotation();
					XMMATRIX matTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
					XMMATRIX matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
					XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matWorld;
					sp.matWorld = XMMatrixTranspose(matWorldTemp);
					sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);
				}
				else if (i == 17 || i == 18 || i == 19) {
					XMMATRIX frontWheelsRotation = VehicleManager::GetInstance().GetBackRightWheelRotation();
					XMMATRIX matTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
					XMMATRIX matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
					XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matWorld;
					sp.matWorld = XMMatrixTranspose(matWorldTemp);
					sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);
				}
				else {
					sp.matWorld = XMMatrixTranspose(matWorld);
					sp.matWorldViewProj = XMMatrixTranspose(matWorld * viewProj);
				}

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
}