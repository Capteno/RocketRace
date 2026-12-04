#pragma once
#include "MeshObject/Object3D.h"
#include "UI/SpriteRenderer.h"

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	class ParticleRenderer : public Object3D
	{
	public:
		ParticleRenderer();
		void Draw() override;
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AddPanel(const std::string& TextureName, const DirectX::XMFLOAT3& _position, float _dx = 0.0f, float _dy = 0.0f);
		void ClearSprites() noexcept { tabSprites.clear(); }
		void Hide(size_t key) noexcept { tabSprites[key].second = false; }
		void Show(size_t key) noexcept { tabSprites[key].second = true; }
	private:
		class CSprite
		{
		public:
			ID3D11ShaderResourceView* pTextureD3D = nullptr;
			DirectX::XMMATRIX matPosDim = DirectX::XMMATRIX();
			DirectX::XMMATRIX matScaling = DirectX::XMMATRIX();
			DirectX::XMMATRIX matTranslation = DirectX::XMMATRIX();
			bool bPanel = false;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			CSprite() noexcept
				: bPanel(false)
				, pTextureD3D(nullptr)
			{
			}
		};
		class CPanel : public CSprite
		{
		public:
			DirectX::XMVECTOR position{};
			DirectX::XMFLOAT2 dimension{};
			CPanel() noexcept
			{
				bPanel = true;
			}
		};

		static CSpriteVertex verts[6];

		virtual void InitEffect();

		std::vector<std::pair<std::unique_ptr<CPanel>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace RocketRace

