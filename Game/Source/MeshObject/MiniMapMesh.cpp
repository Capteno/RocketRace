#include "stdafx.h"
#include "MeshObject/MiniMapMesh.h"

#include "Effects/ShaderManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshObject.h"
#include "MeshObject/Vertex.h"
#include "Resources/ILoader.h"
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
		constantBuffer = DXCreate::CreateConstantBuffer<MiniMapParams>(device->GetD3DDevice());

		effect = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniMap").GetInputLayout();
		pass = effect->GetTechniqueByIndex(0)->GetPassByIndex(0);
	}

	void MiniMapMesh::Draw() {
		ID3D11DeviceContext* ctx = device->GetImmediateContext();
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		ctx->IASetInputLayout(vertexLayout);
		ctx->IASetIndexBuffer(mesh->indexBuffer.Get(), mesh->format, 0);

		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, mesh->vertexBuffer.GetAddressOf(), &stride, &offset);

		ID3DX11EffectSamplerVariable* variableSampler = effect->GetVariableByName("samplerState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("params");
		cb->SetConstantBuffer(constantBuffer.Get());

		const XMMATRIX viewProj = UIManager::GetInstance().GetMatViewProj();
		MiniMapParams sp;
		sp.matWorldViewProj = XMMatrixTranspose(transform.World() * viewProj);

		for (const Submesh& submesh : mesh->submeshes)
		{
			if (submesh.indexCount)
			{
				const Material& mat = mesh->materials[submesh.materialIndex];

				if (mat.textureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
					variableTexture->SetResource(mat.textureD3D);
					sp.hasTexture = 1;
				}
				else
				{
					sp.vAMat = XMLoadFloat4(&mat.ambient);
					sp.hasTexture = 0;
				}

				ctx->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

				pass->Apply(0, ctx);
				ctx->DrawIndexed(submesh.indexCount, submesh.startIndex, 0);
			}
		}
	}
}