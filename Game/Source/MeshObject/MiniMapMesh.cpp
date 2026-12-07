#include "stdafx.h"
#include "MeshObject/MiniMapMesh.h"

#include "Effects/ShaderManager.h"
#include "MeshObject/MeshObject.h"
#include "MeshObject/MeshRenderer.h"
#include "MeshObject/Vertex.h"
#include "Resources/Loader.h"
#include "Resources/resource.h"
#include "UI/UIManager.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>

using namespace DirectX;

namespace RocketRace
{
	void MiniMapMesh::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<MeshRenderer::ShadersParams>(pDevice->GetD3DDevice());

		// ================== MINIPHONG ==================
		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetInputLayout();

		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);
	}

	void MiniMapMesh::Draw() {

		//pDevice->EnableDepthBuffer();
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
		MeshRenderer::ShadersParams sp;
		XMMATRIX viewProj = UIManager::GetInstance().GetMatViewProj();

		sp.matWorld = XMMatrixTranspose(transform.World());
		sp.matWorldViewProj = XMMatrixTranspose(transform.World() * viewProj);

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		/*pDevice->EnableAlphaBlend();
		pDevice->DisableDepthBuffer();*/
		//pDevice->DisableAlphaBlend();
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
				sp.lights[0] = LightParams();
				// Activation de la texture ou non
				if (mat.pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture =
						pEffect->GetVariableByName("textureEntree")->AsShaderResource();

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
		/*pDevice->DisableAlphaBlend();
		pDevice->EnableDepthBuffer();*/
	}

	MiniMapMesh::MiniMapMesh(const ILoader& loader)
	{
		mesh = std::move(Mesh(loader));
		UpdateBoundingBoxWorld();
		InitEffect();
	}
}