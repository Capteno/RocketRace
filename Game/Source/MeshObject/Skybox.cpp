#include "stdafx.h"
#include "MeshObject/Skybox.h"

#include "Camera/CameraManager.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/Vertex.h"
#include "Render/Texture/Texture.h"
#include "Resources/resource.h"
#include "Space/PlanetManager.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

using namespace DirectX;

namespace RocketRace
{
	Skybox::~Skybox()
	{
	}

	// FONCTION : CBloc, constructeur paramétré 
	// BUT : Constructeur d’une classe de bloc 
	// PARAMÈTRES: 
	// dx, dy, dz:dimension en x, y, et z 
	// device: pointeur sur notre objet dispositif 
	Skybox::Skybox()
	{
		mesh = &MeshManager::GetInstance().Get("Skybox", Mesh::MakeSkyboxMesh);
		InitEffect();
	}

	void Skybox::Draw()
	{
		// Obtenir le contexte 
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();

		// Choisir la topologie des primitives 
		immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Source des sommets 
		constexpr UINT stride = sizeof(Vertex);
		constexpr UINT offset = 0;
		immediateContext->IASetVertexBuffers(0, 1, mesh->vertexBuffer.GetAddressOf(), &stride, &offset);

		// Source des index 
		immediateContext->IASetIndexBuffer(mesh->indexBuffer.Get(), mesh->format, 0);

		// input layout des sommets 
		immediateContext->IASetInputLayout(vertexLayout);

		// Initialiser et sélectionner les « constantes » du VS
		ShadersParams sp;

		// On récupère la bonne viewProj en fonction de caméra actuel du moteur
		sp.viewProj = XMMatrixTranspose(CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj());

		immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);

		// Nous n’avons qu’un seul CBuffer 
		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());

		// Activation de la texture 
		ID3DX11EffectShaderResourceVariable* variableTexture;
		variableTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();

		if (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeWarm()) {
			variableTexture->SetResource(textureD3DSun);
		}
		else {
			variableTexture->SetResource(textureD3DMoon);
		}

		// Le sampler state 
		ID3DX11EffectSamplerVariable* variableSampler;
		variableSampler = effect->GetVariableByName("SampleState")->AsSampler();
		variableSampler->SetSampler(0, device->GetSamplerState());

		// **** Rendu de l’objet 
		pass->Apply(0, immediateContext);
		immediateContext->DrawIndexed(mesh->submeshes[0].indexCount, mesh->submeshes[0].startIndex, 0);
	}

	void Skybox::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice());

		// Pour l’effet 
		effect = ShaderManager::GetInstance().GetShader<Vertex>("Skybox").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<Vertex>("Skybox").GetInputLayout();

		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
	}

	void Skybox::SetTexture(Texture* texture, Texture* texture2) noexcept
	{
		textureD3DSun = texture->GetD3DTexture();
		textureD3DMoon = texture2->GetD3DTexture();
	}
}