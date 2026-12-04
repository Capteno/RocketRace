#include "stdafx.h"
#include "MeshObject/VehicleMesh.h"

#include "Camera/CameraManager.h"
#include "Core/MoteurWindows.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightManager.h"
#include "Light/TypeLight.h"
#include "MeshObject/ObjetMesh.h"
#include "MeshObject/Sommet.h"
#include "Render/Texture/TextureManager.h"
#include "Ressource/Chargeur.h"
#include "Ressource/resource.h"

#include <d3dx11effect.h>

using namespace DirectX;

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
	}

	void VehicleMesh::TransfertObjet(const IChargeur& chargeur)
	{
		posWheelFrontLeft = chargeur.GetPosition(2);
		posWheelFrontRight = chargeur.GetPosition(5312);
		posWheelBackLeft = chargeur.GetPosition(842);
		posWheelBackRight = chargeur.GetPosition(6152);

		ObjetMesh::TransfertObjet(chargeur);
	}

	void VehicleMesh::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // si l'objet est dans le frustrum, on le dessine 
		{
			return;
		}

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Sommet);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Initialiser et sélectionner les « constantes » de l’effet
		ShadersParams sp;
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffet->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapsSRV());

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < NombreSubmesh; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				XMMATRIX frontWheelsRotation = XMMatrixIdentity();
				XMMATRIX matWheelTranslation = XMMatrixIdentity();
				XMMATRIX matTranslationInv = XMMatrixIdentity();

				if (i == 0 || i == 1 || i == 2) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontLeft);
					matWheelTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
				}
				else if (i == 3 || i == 4 || i == 5) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackLeft);
					matWheelTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
				}
				else if (i == 14 || i == 15 || i == 16) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontRight);
					matWheelTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
				}
				else if (i == 17 || i == 18 || i == 19) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackRight);
					matWheelTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
				}

				XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matWheelTranslation * matTranslationInit * matWorld;
				sp.matWorld = XMMatrixTranspose(matWorldTemp);
				sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);

				LightManager::GetInstance().GetLightParams(sp.lights, matWorldTemp);

				sp.vAMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Ambient);
				sp.vDMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Diffuse);
				sp.vSMat = XMLoadFloat4(&Material[SubsetMaterialIndex[i]].Specular);
				sp.puissance = Material[SubsetMaterialIndex[i]].Puissance;

				// Activation de la texture ou non
				if (Material[SubsetMaterialIndex[i]].pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
					variableTexture->SetResource(Material[SubsetMaterialIndex[i]].pTextureD3D);
					sp.bTex = 1;
				}
				else
				{
					sp.bTex = 0;
				}

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer.Get());
				pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				// IMPORTANT pour ajuster les param.
				pPasse->Apply(0, pImmediateContext);
				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);
			}
		}

		DetachTexture(variableTextureSM);
		pPasse->Apply(0, pImmediateContext);
	}

	void VehicleMesh::DrawShadowMap(STypeLight::Enum typeLight)
	{
		if (!LightManager::GetInstance().IsObjectInFrustrum(GetBoundingBox(), typeLight) ||
			!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) {
			return;
		}

		const bool isSpot = LightManager::GetInstance().GetLightParams(typeLight).isSpot;
		const bool isProj = LightManager::GetInstance().GetLightParams(typeLight).isProj;

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Sommet);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
		// Initialiser et sélectionner les « constantes » de l’effet
		ShadowMapShadersParams sp;
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(typeLight);

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < NombreSubmesh; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				XMMATRIX frontWheelsRotation = XMMatrixIdentity();
				XMMATRIX matWheelTranslation = XMMatrixIdentity();
				XMMATRIX matTranslationInv = XMMatrixIdentity();

				if (i == 0 || i == 1 || i == 2) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontLeft);
					matWheelTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
				}
				else if (i == 3 || i == 4 || i == 5) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackLeft);
					matWheelTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
				}
				else if (i == 14 || i == 15 || i == 16) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::FrontRight);
					matWheelTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
				}
				else if (i == 17 || i == 18 || i == 19) {
					frontWheelsRotation = VehicleManager::GetInstance().GetWheelRotation(VehicleManager::BackRight);
					matWheelTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
				}

				XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matWheelTranslation * matTranslationInit * matWorld;
				sp.matLightWorldViewProj = XMMatrixTranspose(matWorldTemp * lightViewProj);

				// IMPORTANT pour ajuster les param.
				if (isSpot)
					pPasseSMSpot->Apply(0, pImmediateContext);
				else if (isProj)
					pPasseSMProj->Apply(0, pImmediateContext);
				else
					pPasseSM->Apply(0, pImmediateContext);

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer.Get());
				pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);// si c'est pas dans le frustrum, on draw pas
			}
		}
	}

}