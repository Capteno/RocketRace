#include "stdafx.h"
#include "MeshObject/StormMesh.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "Light/LightManager.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/Texture.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <vector>

using namespace DirectX;

namespace RocketRace
{
	StormMesh::~StormMesh()
	{
	}

	// FONCTION : Bloc, constructeur paramétré 
	// BUT : Constructeur d’une classe de bloc 
	// PARAMÈTRES: 
	// dx, dy, dz:dimension en x, y, et z 
	// pDevice: pointeur sur notre objet dispositif 
	StormMesh::StormMesh(const float dx, const float dy, const float dz)
	{
		// Les points 
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx, dy, 0),
		XMFLOAT3(dx, dy, 0),
		XMFLOAT3(dx, -dy, 0),
		XMFLOAT3(-dx, -dy, 0),
		XMFLOAT3(-dx, dy, 2 * dz),
		XMFLOAT3(-dx, -dy, 2 * dz),
		XMFLOAT3(dx, -dy, 2 * dz),
		XMFLOAT3(dx, dy, 2 * dz)
		};

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		std::vector<Vertex> verts{
			// Le dessous du bloc 
			Vertex(point[3], n3, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[2], n3, XMFLOAT2(0.0f, 1.0f)),
			Vertex(point[6], n3, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[5], n3, XMFLOAT2(1.0f, 0.0f)),
			// Le dessus du bloc 
			Vertex(point[0], n2, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[4], n2, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[7], n2, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[1], n2, XMFLOAT2(0.0f, 1.0f))
			};

		uint16_t index_block[12] =
		{
			0,1,2, // dessous 
			0,2,3, // dessous 
			5,6,7, // dessus 
			5,7,4 // dessus 
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = static_cast<uint32_t>(sizeof(Vertex) * 8);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = verts.data();
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_block);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_block;
		pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		InitEffect();

		vertices = std::move(verts);
		InitBoundingBox(8);
	}

	void StormMesh::Draw()
	{
		if (pTextureD3D == nullptr || !CameraManager::GetInstance().IsObjectInFrustrum(GetBoundingBox())) // pas de texture (SetTexture non appelé) ou hors du frustrum : rien à dessiner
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

		sp.vCamera					= CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, matWorld);

		sp.vAMat					= XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
		sp.vDMat					= XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
		sp.vSMat					= XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

		sp.power				= 1.0f;
		sp.bTex						= (!pTextureD3D) ? 0.0f : 1.0f;

		pImmediateContext->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffect->GetVariableByName("textureEntree") -> AsShaderResource();
		variableTexture->SetResource(pTextureD3D);

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pSampleState.Get());

		// **** Rendu de l’objet 
		pPass->Apply(0, pImmediateContext);
		
		pImmediateContext->DrawIndexed(12, 0, 0);
	}

	void StormMesh::InitEffect()
	{
		// Compilation et chargement du vertex shader 
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();
		// Création d’un tampon pour les constantes du VS 
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ShadersParams);
		bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bd.CPUAccessFlags = 0;
		pConstantBuffer = DXCreate::Buffer(pD3DDevice, bd, nullptr, 0);

		// Pour l’effet 
		pEffect = ShaderManager::GetInstance().GetShader("Storm").GetEffect();
		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);

		// Créer l’organisation des sommets pour le VS de notre effet 
		D3DX11_PASS_SHADER_DESC effectVSDesc;
		pPass->GetVertexShaderDesc(&effectVSDesc);
		D3DX11_EFFECT_SHADER_DESC effectVSDesc2;
		effectVSDesc.pShaderVariable->GetShaderDesc(effectVSDesc.ShaderIndex,
			&effectVSDesc2);
		const void* vsCodePtr = effectVSDesc2.pBytecode;
		unsigned vsCodeLen = effectVSDesc2.BytecodeLength;
		pVertexLayout = DXCreate::InputLayout(pD3DDevice, Vertex::layout,
			Vertex::numElements,
			vsCodePtr,
			vsCodeLen,
			DXE_CREATIONLAYOUT);

		CreateSamplerState();
	}

	void StormMesh::SetTexture(Texture* pTexture) noexcept
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}