#include "stdafx.h"
#include "MeshObject/Skybox.h"

#include "Camera/CameraManager.h"
#include "Render/MeshManager.h"
#include "Render/ShaderManager.h"
#include "Render/Texture/Texture.h"
#include "Render/Vertex.h"
#include "Space/PlanetManager.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	Skybox::Skybox()
	{
		mesh = &MeshManager::GetInstance().Get("Skybox", Mesh::MakeSkyboxMesh);
		InitEffect();
	}

	Skybox::~Skybox()
	{
	}

	void Skybox::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice());

		effect = ShaderManager::GetInstance().GetShader<Vertex>("Skybox").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("Skybox").GetInputLayout();

		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
		paramsVariable = effect->GetConstantBufferByName("Params");
		textureVariable = effect->GetVariableByName("sourceTexture")->AsShaderResource();
		samplerVariable = effect->GetVariableByName("anisotropicWrap")->AsSampler();
	}

	// ==================================================================================================================================================== //
	// ======================================================================= RENDU ====================================================================== //
	// ==================================================================================================================================================== //

	void Skybox::Draw()
	{
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();

		immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Sommets, index et input layout
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		immediateContext->IASetVertexBuffers(0, 1, mesh->vertexBuffer.GetAddressOf(), &stride, &offset);
		immediateContext->IASetIndexBuffer(mesh->indexBuffer.Get(), mesh->format, 0);
		immediateContext->IASetInputLayout(vertexLayout);

		// Constantes du VS : vue-projection de la caméra courante
		ShadersParams sp;
		sp.viewProj = XMMatrixTranspose(CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj());
		immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);
		paramsVariable->SetConstantBuffer(constantBuffer.Get());

		// Soleil dans le biome chaud, lune sinon
		if (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeWarm()) {
			textureVariable->SetResource(textureD3DSun);
		}
		else {
			textureVariable->SetResource(textureD3DMoon);
		}

		samplerVariable->SetSampler(0, device->GetSamplerState());

		pass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(mesh->submeshes[0].indexCount, mesh->submeshes[0].startIndex, 0);
	}

	void Skybox::SetTexture(Texture* texture, Texture* texture2) noexcept
	{
		textureD3DSun = texture->GetD3DTexture();
		textureD3DMoon = texture2->GetD3DTexture();
	}
} // namespace RocketRace
