#pragma once

#include "Render/QuadRenderer.h"

#include <DirectXMath.h>

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	class SpriteRenderer : public QuadRenderer
	{
	private:
		class Sprite
		{
		public:
			ID3D11ShaderResourceView* textureD3D = nullptr;
			DirectX::XMMATRIX matScaling = DirectX::XMMATRIX();
			DirectX::XMMATRIX matRotation = DirectX::XMMATRIX();
			DirectX::XMMATRIX matTranslation = DirectX::XMMATRIX();
			bool isPanel = false;
			float percentage = 0.0f; // Remplissage, lu seulement par le shader "Bar"

			Sprite() noexcept
				: isPanel(false)
				, textureD3D(nullptr)
				, percentage(0)
			{
			}
		};

		// Sprite placé dans le monde : sa matrice est multipliée par la vue-projection de la caméra
		class Panel : public Sprite
		{
		public:
			DirectX::XMFLOAT3 position = DirectX::XMFLOAT3();
			DirectX::XMFLOAT2 dimension = DirectX::XMFLOAT2();

			Panel() noexcept
			{
				isPanel = true;
			}
		};

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP;
			float percentage;
			DirectX::XMFLOAT3 padding; // Complète la structure à un multiple de 16 octets
		};

		ComPtr<ID3D11Buffer> constantBuffer;

		// Sprites par clé (indice), avec leur visibilité
		std::vector<std::pair<std::unique_ptr<Sprite>, bool>> sprites;

		// Sprite placé en pixels ; dx et dy à 0 : dimensions de la texture
		size_t AddScreenSprite(ID3D11ShaderResourceView* texture, int x, int y, int dx, int dy);

	public:
		// ===== Cycle de vie =====
		explicit SpriteRenderer(const std::string& shaderName = "Sprite");
		void Draw();

		// ===== Création des sprites =====
		size_t AddSprite(std::string textureName, int requestedX, int requestedY, int requestedDx = 0, int requestedDy = 0);
		size_t AddSpriteText(ID3D11ShaderResourceView* texture, int requestedX, int requestedY);
		size_t AddPanel(const std::string& textureName, const DirectX::XMFLOAT3& position, float requestedDx = 0.0f, float requestedDy = 0.0f);

		// ===== Modification des sprites =====
		void Hide(size_t key) noexcept { sprites[key].second = false; }
		void Show(size_t key) noexcept { sprites[key].second = true; }

		// Position en pixels convertie en coordonnées logiques : le pixel (0, 0) vaut (-1, 1)
		void Move(size_t key, float newX, float newY) noexcept
		{
			const float x = newX * 2.0f / device->GetWidth() - 1.0f;
			const float y = 1.0f - newY * 2.0f / device->GetHeight();
			sprites[key].first->matTranslation = DirectX::XMMatrixTranslation(x, y, 0.0f);
		}

		void Rotate(size_t key, float angle) noexcept
		{
			/*float x = abs(sin(angle) * 200.0f);
			float y = abs(cos(angle) * 200.0f);
			sprites[key].first->matScaling = XMMatrixScaling((x + y) * 2.0f / device->GetWidth(), (x + y) * 2.0f / device->GetHeight(), 1);*/

			const float scaleX = DirectX::XMVectorGetX(sprites[key].first->matScaling.r[0]) / 2;
			const float scaleY = DirectX::XMVectorGetY(sprites[key].first->matScaling.r[1]) / 2;
			sprites[key].first->matRotation = DirectX::XMMatrixTranslation(-scaleX, -scaleY, 0.0f) * DirectX::XMMatrixRotationZ(angle) * DirectX::XMMatrixTranslation(scaleX, scaleY, 0.0f);
		}

		void SetPercentage(size_t key, float percentage) noexcept { sprites[key].first->percentage = percentage; }
	};
} // namespace RocketRace
