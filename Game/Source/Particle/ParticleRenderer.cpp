#include "stdafx.h"
#include "Particle/ParticleRenderer.h"

#include "Camera/CameraManager.h"
#include "Render/Texture/TextureManager.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <string>

using namespace DirectX;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	ParticleRenderer::ParticleRenderer() :
		QuadRenderer("Sprite"),
		constantBuffer(DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice()))
	{
	}

	void ParticleRenderer::Draw()
	{
		ID3D11DeviceContext* ctx = device->GetImmediateContext();

		BeginDraw(ctx);

		paramsVariable->SetConstantBuffer(constantBuffer.Get());

		Camera& camera = *CameraManager::GetInstance().GetCurrentCamera();
		const XMMATRIX viewProj = camera.GetMatViewProj();
		const XMVECTOR camPos = camera.GetPosition();
		const XMVECTOR camUp = camera.GetUp();

		ShadersParams sp{};
		for (const auto& [sprite, visible] : sprites)
		{
			if (visible) {
				// Rotation qui oriente le panneau face à la caméra (billboard)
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

				textureVariable->SetResource(sprite->textureD3D);
				pass->Apply(0, ctx);
				DrawQuad(ctx);
			}
		}
	}

	// ==================================================================================================================================================== //
	// =============================================================== CRÉATION DES SPRITES =============================================================== //
	// ==================================================================================================================================================== //

	size_t ParticleRenderer::AddPanel(const std::string& textureName, const XMFLOAT3& position, float requestedDx, float requestedDy)
	{
		// ===== Texture =====
		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Panel> panel = std::make_unique<Panel>();
		panel->textureD3D = TextureManager::GetInstance().Get(ws.c_str())->GetD3DTexture();

		// ===== Dimension =====
		// Dimension de la texture si requestedDx et requestedDy valent 0
		if (requestedDx == 0.0f && requestedDy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(panel->textureD3D)->GetDesc(&desc);
			panel->dimension.x = static_cast<float>(desc.Width);
			panel->dimension.y = static_cast<float>(desc.Height);

			// Dimension en facteur de l'écran
			panel->dimension.x = panel->dimension.x * 2.0f / device->GetWidth();
			panel->dimension.y = panel->dimension.y * 2.0f / device->GetHeight();
		}
		else
		{
			panel->dimension.x = static_cast<float>(requestedDx);
			panel->dimension.y = static_cast<float>(requestedDy);
		}

		// ===== Position dans le monde =====
		panel->position = XMVectorSet(position.x, position.y, position.z, 1);
		panel->matScaling = XMMatrixScaling(panel->dimension.x, panel->dimension.y, 1.0f);
		panel->matTranslation = XMMatrixTranslation(position.x, position.y, position.z);

		const size_t n = sprites.size();
		sprites.push_back(std::pair{ std::move(panel), true });
		return n;
	}
} // namespace RocketRace
