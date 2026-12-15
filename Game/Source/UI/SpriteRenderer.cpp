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
		float x, y, dx, dy;
		float factorX, factorY;

		std::wstring ws(textureName.begin(), textureName.end());
		std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
		sprite->textureD3D = TextureManager::GetInstance().Get(ws.c_str())->GetD3DTexture();

		// Dimensions de la texture si requestedDx et requestedDy sont à 0
		if (requestedDx == 0 && requestedDy == 0)
		{
			D3D11_TEXTURE2D_DESC desc;
			DXCreate::TextureFromView(sprite->textureD3D)->GetDesc(&desc);
			dx = static_cast<float>(desc.Width);
			dy = static_cast<float>(desc.Height);
		}
		else
		{
			dx = static_cast<float>(requestedDx);
			dy = static_cast<float>(requestedDy);
		}

		// Dimension en facteur
		factorX = dx * 2.0f / device->GetWidth();
		factorY = dy * 2.0f / device->GetHeight();

		// Position en coordonnées logiques : le pixel (0, 0) vaut (-1, 1)
		x = static_cast<float>(requestedX);
		y = static_cast<float>(requestedY);
		float posX = x * 2.0f / device->GetWidth() - 1.0f;
		float posY = 1.0f - y * 2.0f / device->GetHeight();

		sprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		sprite->matRotation = XMMatrixIdentity();
		sprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);

		const size_t n = sprites.size();
		sprites.push_back(std::pair{ std::move(sprite), true });
		return n;
	}

	size_t SpriteRenderer::AddSpriteText(ID3D11ShaderResourceView* texture, int requestedX, int requestedY)
	{
		std::unique_ptr<Sprite> sprite = std::make_unique<Sprite>();
		sprite->textureD3D = texture;

		D3D11_TEXTURE2D_DESC desc;
		DXCreate::TextureFromView(sprite->textureD3D)->GetDesc(&desc);
		const float dx = static_cast<float>(desc.Width);
		const float dy = static_cast<float>(desc.Height);

		// Dimension en facteur
		const float factorX = dx * 2.0f / device->GetWidth();
		const float factorY = dy * 2.0f / device->GetHeight();

		// Position en coordonnées logiques : le pixel (0, 0) vaut (-1, 1)
		const float x = static_cast<float>(requestedX);
		const float y = static_cast<float>(requestedY);
		const float posX = x * 2.0f / device->GetWidth() - 1.0f;
		const float posY = 1.0f - y * 2.0f / device->GetHeight();

		sprite->matScaling = XMMatrixScaling(factorX, factorY, 1.0f);
		sprite->matRotation = XMMatrixIdentity();
		sprite->matTranslation = XMMatrixTranslation(posX, posY, 0.0f);

		const size_t n = sprites.size();
		sprites.push_back(std::pair{ std::move(sprite), true });
		return n;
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
