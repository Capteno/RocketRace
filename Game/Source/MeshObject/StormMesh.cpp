#include "stdafx.h"
#include "MeshObject/StormMesh.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "Light/LightManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshRenderer.h"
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
		mesh = &MeshManager::GetInstance().Get("Storm", [=](){ return Mesh::MakeStormMesh(dx, dy, dz); });
		UpdateBoundingBoxWorld();
		InitEffect();
	}

	void StormMesh::Draw()
	{
		if (pTextureD3D == nullptr || !CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // pas de texture (SetTexture non appelé) ou hors du frustum : rien à dessiner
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
		pImmediateContext->IASetVertexBuffers(0, 1, mesh->pVertexBuffer.GetAddressOf(), &stride, &offset);

		// Source des index 
		pImmediateContext->IASetIndexBuffer(mesh->pIndexBuffer.Get(), mesh->format, 0);

		// input layout des sommets 
		pImmediateContext->IASetInputLayout(pVertexLayout);

		// Initialiser et sélectionner les « constantes » du VS
		MeshRenderer::ShadersParams sp;

		// On récupère la bonne MatViewProj en fonction de caméra actuel du moteur
		XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		sp.matWorld					= XMMatrixTranspose(transform.World());
		sp.matWorldViewProj			= XMMatrixTranspose(transform.World() * viewProj);

		sp.vCamera					= CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, transform.World());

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
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		// **** Rendu de l’objet 
		pPass->Apply(0, pImmediateContext);
		
		pImmediateContext->DrawIndexed(mesh->submeshes[0].indexCount, mesh->submeshes[0].startIndex, 0);
	}

	void StormMesh::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<MeshRenderer::ShadersParams>(pDevice->GetD3DDevice());

		// Pour l’effet 
		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("Storm").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("Storm").GetInputLayout();

		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);
	}

	void StormMesh::SetTexture(Texture* pTexture) noexcept
	{
		pTextureD3D = pTexture->GetD3DTexture();
	}
}