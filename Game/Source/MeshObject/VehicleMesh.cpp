#include "stdafx.h"
#include "MeshObject/VehicleMesh.h"

#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightManager.h"
#include "Light/TypeLight.h"
#include "MeshObject/MeshObject.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/Loader.h"
#include "Resources/resource.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace RocketRace
{

	VehicleMesh::VehicleMesh(const ILoader& loader, DeviceD3D11* _pDevice)
	{
		// Initialisation des variables
		pDevice = _pDevice;
		// Placer l'objet sur la carte graphique
		TransferObject(loader);

		// Initialisation de l'effet
		InitEffect();
	}

	void VehicleMesh::TransferObject(const ILoader& loader)
	{
		posWheelFrontLeft = loader.GetPosition(2);
		posWheelFrontRight = loader.GetPosition(5312);
		posWheelBackLeft = loader.GetPosition(842);
		posWheelBackRight = loader.GetPosition(6152);

		MeshObject::TransferObject(loader);
	}

	void VehicleMesh::Draw()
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

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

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

	void VehicleMesh::DrawShadowMap(STypeLight::Enum typeLight)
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

		// Dessiner les sous-objets non-transparents
		for (int i = 0; i < SubmeshCount; ++i)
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
					pPassSMSpot->Apply(0, pImmediateContext);
				else if (isProj)
					pPassSMProj->Apply(0, pImmediateContext);
				else
					pPassSM->Apply(0, pImmediateContext);

				// Nous n’avons qu’un seul CBuffer
				ID3DX11EffectConstantBuffer* pCB = pEffectSM->GetConstantBufferByName("param");
				pCB->SetConstantBuffer(pConstantBuffer.Get());
				pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				pImmediateContext->DrawIndexed(indexDrawAmount, indexStart, 0);// si c'est pas dans le frustrum, on draw pas
			}
		}
	}

}