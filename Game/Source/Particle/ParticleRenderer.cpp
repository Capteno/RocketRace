#include "stdafx.h"
#include "Particle/ParticleRenderer.h"

#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
#include "Effects/ShaderManager.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/resource.h"
#include "UI/SpriteRenderer.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <string>

using namespace DirectX;
namespace RocketRace
{
	SpriteVertex ParticleRenderer::verts[6] = {
		SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		SpriteVertex(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f)),
		SpriteVertex(XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f))
	};

	ParticleRenderer::ParticleRenderer()
	{
		device = WindowsEngine::GetInstance().GetDevice();
		ID3D11Device* d3dDevice = device->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(verts);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA initData;
		ZeroMemory(&initData, sizeof(initData));
		initData.pSysMem = verts;
		vertexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONVERTEXBUFFER);
		// Initialisation de l’effet
		InitEffect();
	}
	void ParticleRenderer::InitEffect()
	{
		constantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice());

		// Pour l’effet
		effect = ShaderManager::GetInstance().GetShader<SpriteVertex>("Sprite1").GetEffect();
		vertexLayout = ShaderManager::GetInstance().GetShader<SpriteVertex>("Sprite1").GetInputLayout();

		technique = effect->GetTechniqueByIndex(0);
		pass = technique->GetPassByIndex(0);
	}

	void ParticleRenderer::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* ctx = device->GetImmediateContext();
		
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		constexpr UINT stride = sizeof(SpriteVertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
		ctx->IASetInputLayout(vertexLayout);
		effect->GetVariableByName("SampleState")->AsSampler()->SetSampler(0, device->GetSamplerState());

		ID3DX11EffectConstantBuffer* cb = effect->GetConstantBufferByName("param");
		cb->SetConstantBuffer(constantBuffer.Get());
		ID3DX11EffectShaderResourceVariable* variableTexture = effect->GetVariableByName("textureEntree")->AsShaderResource();
		
		Camera& camera = *CameraManager::GetInstance().GetCurrentCamera();
		const XMMATRIX viewProj = camera.GetMatViewProj();
		const XMVECTOR camPos = camera.GetPosition();
		const XMVECTOR camUp = camera.GetUp();
		
		ShadersParams sp{};
		for (const auto& [sprite, visible] : tabSprites)
		{
			if (visible) {
				// Initialiser et sélectionner les « constantes » de l’effet
				const XMVECTOR dirToCamera = -XMVector3Normalize(camPos - sprite->position);
				const XMVECTOR right = XMVector3Cross(dirToCamera, camUp);
				const XMVECTOR up = XMVector3Cross(dirToCamera, right);
				const XMMATRIX rotation {
					right,			// Colonne 1 : Right
					up,				// Colonne 2 : Up
					dirToCamera,	// Colonne 3 : Forward
					XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f) // Colonne 4 : Translation (0)
				};

				sp.matWVP = XMMatrixTranspose(sprite->matScaling * rotation* sprite->matTranslation * viewProj);
				ctx->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);
				variableTexture->SetResource(sprite->textureD3D);
				pass->Apply(0, ctx);
				ctx->Draw(6, 0);
			}
		}
	}

	size_t ParticleRenderer::AddPanel(const std::string& textureName,
		const XMFLOAT3& position,
		float requestedDx, float requestedDy)
	{
		// Initialisation de la texture
		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Panel> panel = std::make_unique<Panel>();
		panel->textureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir la dimension de la texture si requestedDx et requestedDy sont à 0;
		if (requestedDx == 0.0f && requestedDy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(panel->textureD3D, 0)->GetDesc(&desc);
			panel->dimension.x = static_cast<float>(desc.Width);
			panel->dimension.y = static_cast<float>(desc.Height);
			// Dimension en facteur
			panel->dimension.x = panel->dimension.x * 2.0f / device->GetWidth();
			panel->dimension.y = panel->dimension.y * 2.0f / device->GetHeight();
		}
		else
		{
			panel->dimension.x = static_cast<float>(requestedDx);
			panel->dimension.y = static_cast<float>(requestedDy);
		}
		// Position en coordonnées du monde
		panel->position = XMVectorSet(position.x, position.y, position.z, 1);
		panel->matScaling = XMMatrixScaling(panel->dimension.x,
			panel->dimension.y, 1.0f);
		panel->matTranslation = XMMatrixTranslation(position.x, position.y, position.z);
		panel->matPosDim = XMMatrixScaling(panel->dimension.x,
			panel->dimension.y, 1.0f) *
			XMMatrixTranslation(position.x, position.y, position.z);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(panel), true });
		return n;
	}
	
}