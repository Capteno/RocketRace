#pragma once
#include "MeshObject/Objet3D.h"
#include "UI/AfficheurSprite.h"

#include <memory>
#include <string>
#include <vector>

namespace PM3D
{
	class AfficheurParticule : public Objet3D
	{
	public:
		AfficheurParticule();
		void Draw() override;
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AjouterPanneau(const std::string& NomTexture, const DirectX::XMFLOAT3& _position, float _dx = 0.0f, float _dy = 0.0f);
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
			bool bPanneau = false;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			CSprite() noexcept
				: bPanneau(false)
				, pTextureD3D(nullptr)
			{
			}
		};
		class CPanneau : public CSprite
		{
		public:
			DirectX::XMVECTOR position{};
			DirectX::XMFLOAT2 dimension{};
			CPanneau() noexcept
			{
				bPanneau = true;
			}
		};

		static CSommetSprite sommets[6];

		virtual void InitEffet();

		std::vector<std::pair<std::unique_ptr<CPanneau>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace PM3D

