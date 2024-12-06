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

	void Box::Anime(float tempsEcoule)
	{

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
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();
		XMMATRIX lightSunViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::SUN);
		XMMATRIX lightMoonViewProj = LightManager::GetInstance().GetMatLightViewProj(STypeLight::MOON);

		sp.matWorld					= XMMatrixTranspose(matWorld);
		sp.matWorldViewProj			= XMMatrixTranspose(matWorld * viewProj);
		sp.matSunWorldViewProj		= XMMatrixTranspose(matWorld * lightSunViewProj);
		sp.matMoonWorldViewProj		= XMMatrixTranspose(matWorld * lightMoonViewProj);

		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		sp.vLumiere					= INIT_POS_SUNLIGHT;
		sp.vAEcl					= INIT_SUN_AMBIENT;
		sp.vDEcl					= INIT_SUN_DIFFUSE;
		sp.vSEcl					= INIT_SUN_SPECULAR;

		sp.vLumiere2				= INIT_POS_MOONLIGHT;
		sp.vAEcl2					= INIT_MOON_AMBIENT;
		sp.vDEcl2					= INIT_MOON_DIFFUSE;
		sp.vSEcl2					= INIT_MOON_SPECULAR;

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

		ID3DX11EffectShaderResourceVariable* variableTextureSMSun;
		variableTextureSMSun = pEffet->GetVariableByName("ShadowMapSun")->AsShaderResource();
		variableTextureSMSun->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV(STypeLight::SUN));

		ID3DX11EffectShaderResourceVariable* variableTextureSMMoon;
		variableTextureSMMoon = pEffet->GetVariableByName("ShadowMapMoon")->AsShaderResource();
		variableTextureSMMoon->SetResource(MoteurWindows::GetInstance().GetDispositif()->GetShadowMapSRV(STypeLight::MOON));

		if (sp.bTex == 1) {
			// Activation de la texture 
			ID3DX11EffectShaderResourceVariable* variableTexture;
			variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();
			variableTexture->SetResource(pTextureD3D);
		}

		

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);

		pImmediateContext->DrawIndexed(36, 0, 0);

		variableTextureSMMoon->SetResource(nullptr);
		variableTextureSMSun->SetResource(nullptr);
		pPasse->Apply(0, pImmediateContext);
	}

	void Box::DrawShadowMap(STypeLight::Enum typeLight)
	{
		if (!LightManager::GetInstance().IsObjectInFrustrum(GetBoundingBox(), typeLight) && 
			!CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) {
			return;
		}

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
		XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(typeLight);

		sp.matLightWorldViewProj = XMMatrixTranspose(matWorld * lightViewProj);

		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffetSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer);
		pImmediateContext->UpdateSubresource(pConstantBuffer, 0, nullptr, &sp, 0, 0);

		// **** Rendu de l’objet 
		pPasseSM->Apply(0, pImmediateContext);
		
		pImmediateContext->DrawIndexed(36, 0, 0);
	}

	void Box::SetTexture(Texture* pTexture)
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}
