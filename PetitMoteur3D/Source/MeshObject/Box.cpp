#include "stdafx.h"
#include "MeshObject/Box.h"

#include "Core/MoteurWindows.h"
#include "Light/LightManager.h"
#include "Light/TypeLight.h"
#include "MeshObject/Sommet.h"
#include "Render/Texture/Texture.h"
#include "Ressource/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <vector>

using namespace DirectX;

namespace PM3D
{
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

		std::vector<Sommet> sommets{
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
			};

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
		InitData.pSysMem = sommets.data();
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_bloc);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		InitEffet();

		vertices = std::move(sommets);
		InitBoundingBox(24);
	}

	void Box::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // si l'objet est dans le frustrum, on le dessine 
		{
			return;
		}

		// Obtenir le contexte 
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();

		// Choisir la topologie des primitives 
		pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		constexpr UINT stride = sizeof(Sommet);
		constexpr UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());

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

		sp.puissance				= 1.0f;
		sp.bTex						= (!pTextureD3D) ? 0.0f : 1.0f;

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffet->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapsSRV());

		if (sp.bTex == 1) {
			// Activation de la texture 
			ID3DX11EffectShaderResourceVariable* variableTexture;
			variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
			variableTexture->SetResource(pTextureD3D);
		}

		

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(36, 0, 0);

		DetachTexture(variableTextureSM);
		pPasse->Apply(0, pImmediateContext);
	}

	void Box::DrawShadowMap(STypeLight::Enum typeLight)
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

		// Source des sommets 
		constexpr UINT stride = sizeof(Sommet);
		constexpr UINT offset = 0;
		pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout.Get());

		// Initialiser et sélectionner les « constantes » du VS
		ShadowMapShadersParams sp;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(typeLight);

		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// **** Rendu de l’objet 
		if (isSpot)
			pPasseSMSpot->Apply(0, pImmediateContext);
		else if (isProj)
			pPasseSMProj->Apply(0, pImmediateContext);
		else
			pPasseSM->Apply(0, pImmediateContext);
		
		pImmediateContext->DrawIndexed(36, 0, 0);
	}

	void Box::SetTexture(Texture* pTexture) noexcept
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}
