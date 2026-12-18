#include "stdafx.h"
#include "UI/SpriteRenderer.h"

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

	SpriteRenderer::SpriteRenderer(const std::string& shaderName) :
		QuadRenderer(shaderName),
		constantBuffer(DXCreate::CreateConstantBuffer<ShadersParams>(device->GetD3DDevice()))
	{
	}

	void SpriteRenderer::Draw()
	{
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		BeginDraw(immediateContext);
		device->EnableAlphaBlend();
		device->DisableDepthBuffer();

		for (int i = 0; i < sprites.size(); ++i)
		{
			if (sprites[i].second)
			{
				ShadersParams sp;
				sp.matWVP = XMMatrixTranspose(sprites[i].first->matScaling * sprites[i].first->matRotation * sprites[i].first->matTranslation);
				sp.percentage = sprites[i].first->percentage;

				if (sprites[i].first->isPanel)
				{
					const XMMATRIX& viewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
					sp.matWVP *= viewProj;
				}

				immediateContext->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &sp, 0, 0);
				paramsVariable->SetConstantBuffer(constantBuffer.Get());
				textureVariable->SetResource(sprites[i].first->textureD3D);
				pass->Apply(0, immediateContext);

				DrawQuad(immediateContext);
			}
		}

		device->DisableAlphaBlend();
		device->EnableDepthBuffer();
	}

	// ==================================================================================================================================================== //
	// =============================================================== CRÉATION DES SPRITES =============================================================== //
	// ==================================================================================================================================================== //

	size_t SpriteRenderer::AddSprite(std::string textureName, int requestedX, int requestedY, int requestedDx, int requestedDy)
	{
		const std::wstring ws(textureName.begin(), textureName.end());
		return AddScreenSprite(TextureManager::GetInstance().Get(ws.c_str())->GetD3DTexture(), requestedX, requestedY, requestedDx, requestedDy);
	}

	size_t SpriteRenderer::AddSpriteText(ID3D11ShaderResourceView* texture, int requestedX, int requestedY)
	{
		return AddScreenSprite(texture, requestedX, requestedY, 0, 0);
	}

	size_t SpriteRenderer::AddScreenSprite(ID3D11ShaderResourceView* texture, int x, int y, int dx, int dy)
	{
		std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
		sprite->textureD3D = texture;

		float width = static_cast<float>(dx);
		float height = static_cast<float>(dy);
		if (dx == 0 && dy == 0)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(texture)->GetDesc(&desc);
			width = static_cast<float>(desc.Width);
			height = static_cast<float>(desc.Height);
		}

		// Taille en coordonnées logiques : l'écran mesure 2 de large et 2 de haut
		sprite->matScaling = XMMatrixScaling(width * 2.0f / device->GetWidth(), height * 2.0f / device->GetHeight(), 1.0f);
		sprite->matRotation = XMMatrixIdentity();

		const size_t key = sprites.size();
		sprites.push_back(std::pair{ std::move(sprite), true });
		Move(key, static_cast<float>(x), static_cast<float>(y));
		return key;
	}

	size_t SpriteRenderer::AddPanel(const std::string& textureName, const XMFLOAT3& position, float requestedDx, float requestedDy)
	{
		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Panel> panel = std::make_unique<Panel>();
		panel->textureD3D = TextureManager::GetInstance().Get(ws.c_str())->GetD3DTexture();

		// Dimensions de la texture si requestedDx et requestedDy sont à 0
		if (requestedDx == 0.0f && requestedDy == 0.0f)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(panel->textureD3D)->GetDesc(&desc);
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
		panel->position = position;
		panel->matScaling = XMMatrixScaling(panel->dimension.x, panel->dimension.y, 1.0f);
		panel->matRotation = XMMatrixIdentity();
		panel->matTranslation = XMMatrixTranslation(panel->position.x, panel->position.y, panel->position.z);

		const size_t n = sprites.size();
		sprites.push_back(std::pair{ std::move(panel), true });
		return n;
	}
} // namespace RocketRace
