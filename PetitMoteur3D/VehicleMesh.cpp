#include "stdafx.h"
#include "MoteurWindows.h"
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
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Index buffer
		pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

		// Vertex buffer
		UINT stride = sizeof(Sommet);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);

		// Initialiser et sélectionner les « constantes » de l’effet
		ShadersParams sp;
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();
		XMMATRIX lightSunViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::SUN);
		XMMATRIX lightMoonViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::MOON);

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		sp.vLumiere				= INIT_POS_SUNLIGHT;
		sp.vAEcl				= INIT_SUN_AMBIENT;
		sp.vDEcl				= INIT_SUN_DIFFUSE;
		sp.vSEcl				= INIT_SUN_SPECULAR;

		sp.vLumiere2			= INIT_POS_MOONLIGHT;
		sp.vAEcl2				= INIT_MOON_AMBIENT;
		sp.vDEcl2				= INIT_MOON_DIFFUSE;
		sp.vSEcl2				= INIT_MOON_SPECULAR;

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState);

		ID3DX11EffectShaderResourceVariable* variableTextureSMSun;
		variableTextureSMSun = pEffet->GetVariableByName("ShadowMapSun")->AsShaderResource();
		variableTextureSMSun->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV(STypeLight::SUN));;

		ID3DX11EffectShaderResourceVariable* variableTextureSMMoon;
		variableTextureSMMoon = pEffet->GetVariableByName("ShadowMapMoon")->AsShaderResource();
		variableTextureSMMoon->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV(STypeLight::MOON));

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < NombreSubmesh; ++i)
		{
			int indexStart = SubsetIndex[i];
			int indexDrawAmount = SubsetIndex[i + 1] - SubsetIndex[i];
			if (indexDrawAmount)
			{
				XMMATRIX frontWheelsRotation = XMMatrixIdentity();
				XMMATRIX matTranslation = XMMatrixIdentity();
				XMMATRIX matTranslationInv = XMMatrixIdentity();

				if (i == 0 || i == 1 || i == 2) {
					frontWheelsRotation = VehicleManager::GetInstance().GetFrontLeftWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
				}
				else if (i == 3 || i == 4 || i == 5) {
					frontWheelsRotation = VehicleManager::GetInstance().GetBackLeftWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
				}
				else if (i == 14 || i == 15 || i == 16) {
					frontWheelsRotation = VehicleManager::GetInstance().GetFrontRightWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
				}
				else if (i == 17 || i == 18 || i == 19) {
					frontWheelsRotation = VehicleManager::GetInstance().GetBackRightWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
				}

				XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matTranslationInit * matWorld;
				sp.matWorld = XMMatrixTranspose(matWorldTemp);
				sp.matWorldViewProj = XMMatrixTranspose(matWorldTemp * viewProj);
				sp.matSunWorldViewProj = XMMatrixTranspose(matWorldTemp * lightSunViewProj);
				sp.matMoonWorldViewProj = XMMatrixTranspose(matWorldTemp * lightMoonViewProj);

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
				pCB->SetConstantBuffer(pConstantBuffer);
				pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

				// IMPORTANT pour ajuster les param.
				pPasse->Apply(0, pImmediateContext);
				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);
			}
		}

		variableTextureSMSun->SetResource(nullptr);
		variableTextureSMMoon->SetResource(nullptr);
		pPasse->Apply(0, pImmediateContext);
	}

	void VehicleMesh::DrawShadowMap(STypeLight::Enum typeLight)
	{
		if (!LightManager::GetInstance().IsObjectInFrustrum(GetBoundingBox(), typeLight) &&
			!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) {
			return;
		}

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
				XMMATRIX matTranslation = XMMatrixIdentity();
				XMMATRIX matTranslationInv = XMMatrixIdentity();

				if (i == 0 || i == 1 || i == 2) {
					frontWheelsRotation = VehicleManager::GetInstance().GetFrontLeftWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelFrontLeft.x, posWheelFrontLeft.y, posWheelFrontLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontLeft.x, -posWheelFrontLeft.y, -posWheelFrontLeft.z);
				}
				else if (i == 3 || i == 4 || i == 5) {
					frontWheelsRotation = VehicleManager::GetInstance().GetBackLeftWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelBackLeft.x, posWheelBackLeft.y, posWheelBackLeft.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackLeft.x, -posWheelBackLeft.y, -posWheelBackLeft.z);
				}
				else if (i == 14 || i == 15 || i == 16) {
					frontWheelsRotation = VehicleManager::GetInstance().GetFrontRightWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelFrontRight.x, posWheelFrontRight.y, posWheelFrontRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelFrontRight.x, -posWheelFrontRight.y, -posWheelFrontRight.z);
				}
				else if (i == 17 || i == 18 || i == 19) {
					frontWheelsRotation = VehicleManager::GetInstance().GetBackRightWheelRotation();
					matTranslation = XMMatrixTranslation(posWheelBackRight.x, posWheelBackRight.y, posWheelBackRight.z);
					matTranslationInv = XMMatrixTranslation(-posWheelBackRight.x, -posWheelBackRight.y, -posWheelBackRight.z);
				}

				XMMATRIX matWorldTemp = matTranslationInv * frontWheelsRotation * matTranslation * matTranslationInit * matWorld;
				sp.matLightWorldViewProj = XMMatrixTranspose(matWorldTemp * lightViewProj);

				// IMPORTANT pour ajuster les param.
				pPasseSM->Apply(0, pImmediateContext);

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer);
				pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);// si c'est pas dans le frustrum, on draw pas
			}
		}
	}

}