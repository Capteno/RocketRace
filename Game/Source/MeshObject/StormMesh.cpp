#include "stdafx.h"
#include "MeshObject/StormMesh.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "Light/LightManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshRenderer.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/Texture.h"
#include "resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <vector>

using namespace DirectX;

namespace RocketRace
{
	StormMesh::StormMesh(const float dx, const float dy, const float dz)
	{
		mesh = &MeshManager::GetInstance().Get("Storm", [=](){ return Mesh::MakeStormMesh(dx, dy, dz); });
		UpdateBoundingBoxWorld();
		
		constantBuffer = DXCreate::CreateConstantBuffer<StormParams>(device->GetD3DDevice());

		effect = ShaderManager::GetInstance().GetShader<Vertex>("Storm").GetEffect();
		pass = effect->GetTechniqueByIndex(0)->GetPassByIndex(0);
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("Storm").GetInputLayout();
	}

	void StormMesh::Draw()
	{
		if (stormTexture == nullptr || !CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // pas de texture (SetTexture non appelé) ou hors du frustum : rien à dessiner
		{
			return;
		}

		ID3D11DeviceContext* ctx = device->GetImmediateContext();

		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, mesh->vertexBuffer.GetAddressOf(), &stride, &offset);
		ctx->IASetIndexBuffer(mesh->indexBuffer.Get(), mesh->format, 0);
		ctx->IASetInputLayout(vertexLayout);

		const XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();
		const StormParams sp{.matWorldViewProj = XMMatrixTranspose(transform.World() * viewProj)};

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("stormParams");
		cb->SetConstantBuffer(constantBuffer.Get());
		ctx->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		ID3DX11EffectShaderResourceVariable* variableTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(stormTexture);

		pass->Apply(0, ctx);
		
		ctx->DrawIndexed(mesh->submeshes[0].indexCount, mesh->submeshes[0].startIndex, 0);
	}
}