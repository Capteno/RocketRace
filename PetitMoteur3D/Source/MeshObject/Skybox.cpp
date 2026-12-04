#include "stdafx.h"
#include "MeshObject/Skybox.h"

#include "Camera/CameraManager.h"
#include "Effet/ShaderManager.h"
#include "MeshObject/Sommet.h"
#include "Render/Texture/Texture.h"
#include "Ressource/resource.h"
#include "Space/PlanetManager.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace PM3D
{
	Skybox::~Skybox()
	{
	}

	// FONCTION : CBloc, constructeur paramétré 
	// BUT : Constructeur d’une classe de bloc 
	// PARAMÈTRES: 
	// dx, dy, dz:dimension en x, y, et z 
	// pDispositif: pointeur sur notre objet dispositif 
	Skybox::Skybox(const float dx, const float dy, const float dz)
	{
		// Les points 
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx / 2, dy / 2, -dz / 2),
		XMFLOAT3(dx / 2, dy / 2, -dz / 2),
		XMFLOAT3(dx / 2, -dy / 2, -dz / 2),
		XMFLOAT3(-dx / 2, -dy / 2, -dz / 2),
		XMFLOAT3(-dx / 2, dy / 2, dz / 2),
		XMFLOAT3(-dx / 2, -dy / 2, dz / 2),
		XMFLOAT3(dx / 2, -dy / 2, dz / 2),
		XMFLOAT3(dx / 2, dy / 2, dz / 2)
		};

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		Sommet sommets[24] =
		{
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
			2,1,0, // devant 
			3,2,0, // devant 
			7,6,5, // arrière 
			4,7,5, // arrière 
			10,9,8, // dessous 
			11,10,8, // dessous 
			15,14,13, // dessus 
			12,15,13, // dessus 
			17,16,19, // gauche 
			18,17,19, // gauche 
			22,21,20, // droite 
			23,22,20 // droite 
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(sommets);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets;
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
	}

	void Skybox::Draw()
	{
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

		// On récupère la bonne viewProj en fonction de caméra actuel du moteur
		sp.viewProj = XMMatrixTranspose(CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj());

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffet->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffet->GetVariableByName("textureEntree")->AsShaderResource();

		if (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeWarm()) {
			variableTexture->SetResource(pTextureD3DSun);
		}
		else {
			variableTexture->SetResource(pTextureD3DMoon);
		}

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffet->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		// **** Rendu de l’objet 
		pPasse->Apply(0, pImmediateContext);
		pImmediateContext->DrawIndexed(36, 0, 0);
	}

	void Skybox::InitEffet()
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
		pConstantBuffer = DXCreate::Buffer(pD3DDevice, bd, nullptr, 0);

		// Pour l’effet 
		pEffet = ShaderManager::GetInstance().GetShader("Skybox").GetEffet();
		pTechnique = pEffet->GetTechniqueByIndex(0);
		pPasse = pTechnique->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet 
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPasse->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, Sommet::layout,
			Sommet::numElements,
			vsCodePtr,
			vsCodeLen,
			DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void Skybox::SetTexture(Texture* pTexture, Texture* pTexture2) noexcept
	{
		pTextureD3DSun = pTexture->GetD3DTexture();
		pTextureD3DMoon = pTexture2->GetD3DTexture();
	}
}