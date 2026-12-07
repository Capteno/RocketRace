#include "stdafx.h"
#include "MeshObject/MeshObject.h"

#include "Core/WindowsEngine.h"
#include "Light/LightManager.h"
#include "Light/LightId.h"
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
		mesh = std::move(Mesh{loader});
		UpdateBoundingBoxWorld();
		InitEffect();
	}

	void MeshObject::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // si l'objet est dans le frustum, on le dessine 
		{
			return;
		}

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Index buffer
		pImmediateContext->IASetIndexBuffer(mesh.pIndexBuffer.Get(), mesh.format, 0);

		// Vertex buffer
		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, mesh.pVertexBuffer.GetAddressOf(), &stride, &offset);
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
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffect->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(WindowsEngine::GetInstance().GetDevice()->GetShadowMapsSRV());
		
		// Dessiner les sous-objets non-transparents
		for (const Submesh& submesh : mesh.submeshes)
		{
			const int startIndex = submesh.startIndex;
			const int indexCount = submesh.indexCount;
			const int matIndex = submesh.materialIndex;
			if (indexCount)
			{
				const Material& mat = mesh.materials[matIndex];
				sp.vAMat = XMLoadFloat4(&mat.Ambient);
				sp.vDMat = XMLoadFloat4(&mat.Diffuse);
				sp.vSMat = XMLoadFloat4(&mat.Specular);
				sp.power = mat.Power;

				// Activation de la texture ou non
				if (mat.pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();

					variableTexture->SetResource(mat.pTextureD3D);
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

				pImmediateContext->DrawIndexed(indexCount, startIndex, 0);
			}
		}

		DXCreate::DetachTexture(variableTextureSM);
		pPass->Apply(0, pImmediateContext);

	}

	void MeshObject::DrawShadowMap(LightId lightId)
	{
		if (!LightManager::GetInstance().IsObjectInFrustum(GetBoundingBox(), lightId) ||
			!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) {
			return;
		}

		const bool isSpot = LightManager::GetInstance().GetLightParams(lightId).isSpot;
		const bool isProj = LightManager::GetInstance().GetLightParams(lightId).isProj;

		// Obtenir le contexte
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		// Choisir la topologie des primitives
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		// input layout des sommets
		pImmediateContext->IASetInputLayout(pVertexLayout);
		// Index buffer
		pImmediateContext->IASetIndexBuffer(mesh.pIndexBuffer.Get(), mesh.format, 0);

		// Vertex buffer
		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, mesh.pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Initialiser et sélectionner les « constantes » de l’effet
		const XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(lightId);
		ShadowMapShadersParams sp;
		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		// Nous n’avons qu’un seul CBuffer
		ID3DX11EffectConstantBuffer* pCB = pEffectSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffectSM->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(LightManager::GetInstance().GetMask(lightId));

		// Dessiner les sous-objets non-transparents
		for (const Submesh& submesh : mesh.submeshes)
		{
			const int startIndex = submesh.startIndex;
			const int indexCount = submesh.indexCount;

			if (indexCount)
			{
				// IMPORTANT pour ajuster les param.
				if (isSpot)
					pPassSMSpot->Apply(0, pImmediateContext);
				else if (isProj)
					pPassSMProj->Apply(0, pImmediateContext);
				else
					pPassSM->Apply(0, pImmediateContext);
				
				pImmediateContext->DrawIndexed(indexCount, startIndex, 0); // si c'est pas dans le frustum, on draw pas
			}
		}
	}
}