#include "stdafx.h"
#include "MeshObject/Box.h"

#include "Core/WindowsEngine.h"
#include "Light/LightManager.h"
#include "Light/LightId.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/Texture.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <vector>

using namespace DirectX;

namespace RocketRace
{
	Box::~Box()
	{
	}

	Box::Box(const float dx, const float dy, const float dz)
	{
		mesh.MakeBoxMesh(dx, dy, dz);
		UpdateBoundingBoxWorld();
		InitEffect();
	}

	void Box::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // si l'objet est dans le frustum, on le dessine 
		{
			return;
		}

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();

		// Choisir la topologie des primitives 
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, mesh.pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(mesh.pIndexBuffer.Get(), mesh.format, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		sp.matWorld					= XMMatrixTranspose(matWorld);
		sp.matWorldViewProj			= XMMatrixTranspose(matWorld * viewProj);

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, matWorld);

		sp.vAMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vSMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);

		sp.power				= 1.0f;
		sp.bTex						= (!pTextureD3D) ? 0.0f : 1.0f;

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffect->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(WindowsEngine::GetInstance().GetDevice()->GetShadowMapsSRV());

		if (sp.bTex == 1) {
			// Activation de la texture 
			ID3DX11EffectShaderResourceVariable* variableTexture;
			variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();
			variableTexture->SetResource(pTextureD3D);
		}

		

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		// **** Rendu de l’objet 
		pPass->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(mesh.submeshes[0].indexCount, mesh.submeshes[0].startIndex, 0);

		DXCreate::DetachTexture(variableTextureSM);
		pPass->Apply(0, pImmediateContext);
	}

	void Box::DrawShadowMap(LightId lightId)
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

		// Source des index 
		pImmediateContext->IASetIndexBuffer(mesh.pIndexBuffer.Get(), mesh.format, 0);

		// Source des sommets 
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, mesh.pVertexBuffer.GetAddressOf(), &stride, &offset);


		// Initialiser et sélectionner les « constantes » du VS
		const XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(lightId);
		ShadowMapShadersParams sp;
		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffectSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// **** Rendu de l’objet 
		if (isSpot)
			pPassSMSpot->Apply(0, pImmediateContext);
		else if (isProj)
			pPassSMProj->Apply(0, pImmediateContext);
		else
			pPassSM->Apply(0, pImmediateContext);
		
		pImmediateContext->DrawIndexed(mesh.submeshes[0].indexCount, mesh.submeshes[0].startIndex, 0);
	}
}
