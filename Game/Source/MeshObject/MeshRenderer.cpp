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
		ID3D11Device* pDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		pConstantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(pDevice);
		pEffect = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("MiniPhongSMPCF").GetInputLayout();
		ID3DX11EffectTechnique* pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);

		pConstantBufferSM = DXCreate::CreateConstantBuffer<ShadowMapShadersParams>(pDevice);
		pEffectSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetEffect();
		pVertexLayoutSM = ShaderManager::GetInstance().GetShader<Vertex>("ShadowMap").GetInputLayout();
		ID3DX11EffectTechnique* pTechniqueSM = pEffectSM->GetTechniqueByIndex(0);
		pPassSM = pTechniqueSM->GetPassByIndex(0);
		pPassSMSpot = pTechniqueSM->GetPassByIndex(1);
		pPassSMProj = pTechniqueSM->GetPassByIndex(2);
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
		DeviceD3D11* pDevice = WindowsEngine::GetInstance().GetDevice();

		ID3D11DeviceContext* ctx = pDevice->GetImmediateContext();
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		ctx->IASetInputLayout(layout);
		ctx->IASetIndexBuffer(mesh.pIndexBuffer.Get(), mesh.format, 0);
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, mesh.pVertexBuffer.GetAddressOf(), &stride, &offset);
	}

	void MeshRenderer::DrawRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world)
	{
		DeviceD3D11* pDevice = WindowsEngine::GetInstance().GetDevice();
		ID3D11DeviceContext* ctx = pDevice->GetImmediateContext();

		Bind(mesh, pVertexLayout);

		const XMMATRIX viewProj = CameraManager::GetInstance().GetCurrentMatViewProj();

		ShadersParams sp;
		sp.matWorldViewProj = XMMatrixTranspose(world * viewProj);
		sp.matWorld = XMMatrixTranspose(world);
		sp.vCamera = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();

		LightManager::GetInstance().GetLightParams(sp.lights, world);

		// Le sampler state
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = pEffect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectShaderResourceVariable* variableTextureSM;
		variableTextureSM = pEffect->GetVariableByName("ShadowMaps")->AsShaderResource();
		variableTextureSM->SetResource(WindowsEngine::GetInstance().GetDevice()->GetShadowMapsSRV());

		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());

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
				sp.vAMat = XMLoadFloat4(&mat.Ambient);
				sp.vDMat = XMLoadFloat4(&mat.Diffuse);
				sp.vSMat = XMLoadFloat4(&mat.Specular);
				sp.power = mat.Power;

				// Activation de la texture ou non
				if (mat.pTextureD3D != nullptr)
				{
					ID3DX11EffectShaderResourceVariable* variableTexture;
					variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();

					variableTexture->SetResource(mat.pTextureD3D);
					sp.bTex = 1;
				}
				else
				{
					sp.bTex = 0;
				}

				ctx->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);
				pPass->Apply(0, ctx);
				ctx->DrawIndexed(indexCount, startIndex, 0);
			}
		}

		DXCreate::DetachTexture(variableTextureSM);
		pPass->Apply(0, ctx);
	}

	void MeshRenderer::DrawShadowRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world, LightId lightId)
	{
		DeviceD3D11* pDevice = WindowsEngine::GetInstance().GetDevice();
		ID3D11DeviceContext* ctx = pDevice->GetImmediateContext();

		const bool isSpot = LightManager::GetInstance().GetLightParams(lightId).isSpot;
		const bool isProj = LightManager::GetInstance().GetLightParams(lightId).isProj;

		Bind(mesh, pVertexLayoutSM);

		// Initialiser et sélectionner les « constantes » de l’effet
		const XMMATRIX lightViewProj = LightManager::GetInstance().GetMatLightViewProj(lightId);
		ShadowMapShadersParams sp;
		sp.matLightWorldViewProj = XMMatrixTranspose(world * lightViewProj);

		// Nous n’avons qu’un seul CBuffer
		ID3DX11EffectConstantBuffer* pCB = pEffectSM->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBufferSM.Get());
		ctx->UpdateSubresource(pConstantBufferSM.Get(), 0, nullptr, &sp, 0, 0);

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = pEffectSM->GetVariableByName("textureEntree")->AsShaderResource();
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
					pPassSMSpot->Apply(0, ctx);
				else if (isProj)
					pPassSMProj->Apply(0, ctx);
				else
					pPassSM->Apply(0, ctx);

				ctx->DrawIndexed(indexCount, startIndex, 0); // si c'est pas dans le frustum, on draw pas
			}
		}
	}
}
