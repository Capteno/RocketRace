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
		pDevice = WindowsEngine::GetInstance().GetDevice();
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(verts);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = verts;
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		// Initialisation de l’effet
		InitEffect();
	}
	void ParticleRenderer::InitEffect()
	{
		pConstantBuffer = DXCreate::CreateConstantBuffer<ShadersParams>(pDevice->GetD3DDevice());

		// Pour l’effet
		pEffect = ShaderManager::GetInstance().GetShader<SpriteVertex>("Sprite1").GetEffect();
		pVertexLayout = ShaderManager::GetInstance().GetShader<SpriteVertex>("Sprite1").GetInputLayout();

		pTechnique = pEffect->GetTechniqueByIndex(0);
		pPass = pTechnique->GetPassByIndex(0);
	}

	void ParticleRenderer::Draw()
	{
		// Obtenir le contexte
		ID3D11DeviceContext* ctx = pDevice->GetImmediateContext();
		
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		constexpr UINT stride = sizeof(SpriteVertex);
		constexpr UINT offset = 0;
		ctx->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
		ctx->IASetInputLayout(pVertexLayout);
		pEffect->GetVariableByName("SampleState")->AsSampler()->SetSampler(0, pDevice->GetSamplerState());

		ID3DX11EffectConstantBuffer* pCB = pEffect->GetConstantBufferByName("param");
		pCB->SetConstantBuffer(pConstantBuffer.Get());
		ID3DX11EffectShaderResourceVariable* variableTexture = pEffect->GetVariableByName("textureEntree")->AsShaderResource();
		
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
				ctx->UpdateSubresource(pConstantBuffer.Get(), 0, nullptr, &sp, 0, 0);
				variableTexture->SetResource(sprite->pTextureD3D);
				pPass->Apply(0, ctx);
				ctx->Draw(6, 0);
			}
		}
	}

	size_t ParticleRenderer::AddPanel(const std::string& TextureName,
		const XMFLOAT3& _position,
		float _dx, float _dy)
	{
		// Initialisation de la texture
		std::wstring ws(TextureName.begin(), TextureName.end());
		std::unique_ptr<CPanel> pPanel = std::make_unique<CPanel>();
		pPanel->pTextureD3D =
			TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
		// Obtenir la dimension de la texture si _dx et _dy sont à 0;
		if (_dx == 0.0f && _dy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(pPanel->pTextureD3D, 0)->GetDesc(&desc);
			pPanel->dimension.x = static_cast<float>(desc.Width);
			pPanel->dimension.y = static_cast<float>(desc.Height);
			// Dimension en facteur
			pPanel->dimension.x = pPanel->dimension.x * 2.0f / pDevice->GetWidth();
			pPanel->dimension.y = pPanel->dimension.y * 2.0f / pDevice->GetHeight();
		}
		else
		{
			pPanel->dimension.x = static_cast<float>(_dx);
			pPanel->dimension.y = static_cast<float>(_dy);
		}
		// Position en coordonnées du monde
		pPanel->position = XMVectorSet(_position.x, _position.y, _position.z, 1);
		pPanel->matScaling = XMMatrixScaling(pPanel->dimension.x,
			pPanel->dimension.y, 1.0f);
		pPanel->matTranslation = XMMatrixTranslation(_position.x, _position.y, _position.z);
		pPanel->matPosDim = XMMatrixScaling(pPanel->dimension.x,
			pPanel->dimension.y, 1.0f) *
			XMMatrixTranslation(_position.x, _position.y, _position.z);
		// On l’ajoute à notre vecteur
		const size_t n = tabSprites.size();
		tabSprites.push_back(std::pair{ std::move(pPanel), true });
		return n;
	}
	
}