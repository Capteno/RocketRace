#include "stdafx.h"
#include "MeshObject/MiniMapMesh.h"

#include "Effects/ShaderManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshObject.h"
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
	MiniMapMesh::MiniMapMesh(const ILoader& loader) : MeshObject{loader}
	{
		InitEffect();
	}

	void MiniMapMesh::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<MiniMapParams>(pDevice->GetD3DDevice());

		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetInputLayout();
		pPass = pEffect->GetTechniqueByIndex(0)->GetPassByIndex(0);
	}

	void MiniMapMesh::Draw() {
		ID3D11DeviceContext* ctx = pDevice->GetImmediateContext();
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		ctx->IASetInputLayout(pVertexLayout);
		ctx->IASetIndexBuffer(mesh->pIndexBuffer.Get(), mesh->format, 0);

		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, mesh->pVertexBuffer.GetAddressOf(), &stride, &offset);

		ID3DX11EffectSamplerVariable* variableSampler = pEffect->GetVariableByName("samplerState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("params");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

		const XMMATRIX viewProj = UIManager::GetInstance().GetMatViewProj();
		MiniMapParams sp;
		sp.matWorldViewProj = XMMatrixTranspose(transform.World() * viewProj);

		for (const Submesh& submesh : mesh->submeshes)
		{
			if (submesh.indexCount)
			{
				const Material& mat = mesh->materials[submesh.materialIndex];

				if (mat.pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();
					variableTexture->SetResource(mat.pTextureD3D);
					sp.bTex = 1;
				}
				else
				{
					sp.vAMat = XMLoadFloat4(&mat.Ambient);
					sp.bTex = 0;
				}

				ctx->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				pPass->Apply(0, ctx);
				ctx->DrawIndexed(submesh.indexCount, submesh.startIndex, 0);
			}
		}
	}
}