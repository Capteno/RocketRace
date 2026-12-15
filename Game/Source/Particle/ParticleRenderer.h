#pragma once

#include "Render/QuadRenderer.h"

#include <vector>

namespace RocketRace
{
	class ParticleRenderer : public QuadRenderer
	{
	private:
		class Sprite
		{
		public:
			ID3D11ShaderResourceView* textureD3D = nullptr;
			DirectX::XMMATRIX matScaling = DirectX::XMMATRIX();
			DirectX::XMMATRIX matTranslation = DirectX::XMMATRIX();
			bool isPanel = false;

			Sprite() noexcept
				: isPanel(false)
				, textureD3D(nullptr)
			{
			}
		};

		class Panel : public Sprite
		{
		public:
			DirectX::XMVECTOR position{};
			DirectX::XMFLOAT2 dimension{};

			Panel() noexcept
			{
				isPanel = true;
			}
		};

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // La matrice totale
		};

		ComPtr<ID3D11Buffer> constantBuffer;

		// Panneaux par clé (indice), avec leur visibilité. Stockés par valeur : vidés à chaque image,
		// le vecteur garde sa capacité et n'alloue plus.
		std::vector<std::pair<Panel, bool>> sprites;

	public:
		// ===== Cycle de vie =====
		ParticleRenderer();
		void Draw();

		// ===== Création des sprites =====
		size_t AddPanel(ID3D11ShaderResourceView* texture, const DirectX::XMFLOAT3& position, float requestedDx = 0.0f, float requestedDy = 0.0f);
		void ClearSprites() noexcept { sprites.clear(); }

		// ===== Modification des sprites =====
		void Hide(size_t key) noexcept { sprites[key].second = false; }
		void Show(size_t key) noexcept { sprites[key].second = true; }
	};
} // namespace RocketRace
