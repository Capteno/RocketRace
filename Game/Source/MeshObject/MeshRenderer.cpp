#include "stdafx.h"
#include "Core/WindowsEngine.h"
#include "MeshObject/MeshRenderer.h"
#include "Effects/ShaderManager.h"
#include "Utils/DXCreate.h"

#include <DirectXMath.h>

using namespace DirectX;

namespace RocketRace
{
	void MeshRenderer::Init()
	{
		ID3D11Device* device = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		constantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(device);
		effect = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetInputLayout();
		ID3DX11EffectTechnique* technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);

		constantBufferSM = DXCreate::CreateConstantBuffer<ShadowMapShadersParams>(device);
		effectSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetEffect();
		vertexLayoutSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetInputLayout();
		ID3DX11EffectTechnique* techniqueSM = effectSM->GetTechniqueByIndex(0);
		passSM = techniqueSM->GetPassByIndex(0);
		passSMSpot = techniqueSM->GetPassByIndex(1);
		passSMProj = techniqueSM->GetPassByIndex(2);
	}

	void MeshRenderer::Draw(const Mesh& mesh, DirectX::FXMMATRIX world)
	{
		DrawRange(mesh, 0, mesh.submeshes.size(), world);
	}

	void MeshRenderer::DrawSubmesh(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world)
	{
		DrawRange(mesh, i, i + 1, world);
	}

	void MeshRenderer::DrawShadow(const Mesh& mesh, DirectX::FXMMATRIX world, LightId lightId)
	{
		DrawShadowRange(mesh, 0, mesh.submeshes.size(), world, lightId);
	}

	void MeshRenderer::DrawSubmeshShadow(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world, LightId lightId)
	{
		DrawShadowRange(mesh, i, i + 1, world, lightId);
	}

	void MeshRenderer::Bind(const Mesh& mesh, ID3D11InputLayout* layout)
	{
		DeviceD3D11* device = WindowsEngine::GetInstance().GetDevice();

		ID3D11DeviceContext* ctx = device->GetImmediateContext();
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		ctx->IASetInputLayout(layout);
		ctx->IASetIndexBuffer(mesh.indexBuffer.Get(), mesh.format, 0);
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, mesh.vertexBuffer.GetAddressOf(), &stride, &offset);
	}

	void MeshRenderer::DrawRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world)
	{
		DeviceD3D11* device = WindowsEngine::GetInstance().GetDevice();
		ID3D11DeviceContext* ctx = device->GetImmediateContext();

		Bind(mesh, vertexLayout);

		const XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		ShadersParams sp;
		sp.matWorldViewProj = XMMatrixTranspose(world * viewProj);
		sp.matWorld = XMMatrixTranspose(world);
		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, world);

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = effect->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(WindowsEngine::GetInstance().GetDevice()->GetShadowMapsSRV());

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());

		// Dessiner les sous-objets non-transparents
		for (size_t i = first; i < last; ++i)
		{
			const Submesh& submesh = mesh.submeshes[i];
			const int startIndex = submesh.startIndex;
			const int indexCount = submesh.indexCount;
			const int matIndex = submesh.materialIndex;
			if (indexCount)
			{
				const Material& mat = mesh.materials[matIndex];
				sp.vAMat = XMLoadFloat4(&mat.ambient);
				sp.vDMat = XMLoadFloat4(&mat.diffuse);
				sp.vSMat = XMLoadFloat4(&mat.specular);
				sp.power = mat.power;

				// Activation de la texture ou non
				if (mat.textureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();

					variableTexture->SetResource(mat.textureD3D);
					sp.hasTexture = 1;
				}
				else
				{
					sp.hasTexture = 0;
				}

				ctx->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);
				pass->Apply(0, ctx);
				ctx->DrawIndexed(indexCount, startIndex, 0);
			}
		}

		DXCreate::DetachTexture(variableTextureSM);
		pass->Apply(0, ctx);
	}

	void MeshRenderer::DrawShadowRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world, LightId lightId)
	{
		DeviceD3D11* device = WindowsEngine::GetInstance().GetDevice();
		ID3D11DeviceContext* ctx = device->GetImmediateContext();

		const bool isSpot = LightManager::GetInstance().GetLightParams(lightId).isSpot;
		const bool isProj = LightManager::GetInstance().GetLightParams(lightId).isProj;

		Bind(mesh, vertexLayoutSM);

		// Initialiser et sélectionner les « constantes » de l’effet
		const XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(lightId);
		ShadowMapShadersParams sp;
		sp.matLightWorldViewProj = XMMatrixTranspose(world * lightViewProj);

		// Nous n’avons qu’un seul CBuffer
		ID3DX11EffectConstantBuffer* cb = effectSM->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBufferSM.Get());
		ctx->UpdateSubresource(constantBufferSM.Get(), 0, nullptr, &sp, 0, 0);

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = effectSM->GetVariableByName("textureEntree")->AsShaderResource();
		variableTexture->SetResource(LightManager::GetInstance().GetMask(lightId));

		// Dessiner les sous-objets non-transparents
		for (size_t i = first; i < last; ++i)
		{
			const Submesh& submesh = mesh.submeshes[i];
			const int startIndex = submesh.startIndex;
			const int indexCount = submesh.indexCount;

			if (indexCount)
			{
				if (isSpot)
					passSMSpot->Apply(0, ctx);
				else if (isProj)
					passSMProj->Apply(0, ctx);
				else
					passSM->Apply(0, ctx);

				ctx->DrawIndexed(indexCount, startIndex, 0); // si c'est pas dans le frustum, on draw pas
			}
		}
	}
}
