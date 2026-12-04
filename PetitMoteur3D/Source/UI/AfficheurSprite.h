#pragma once
#include "Dispositif/DispositifD3D11.h"
#include "MeshObject/Objet3D.h"

#include <memory>
#include <string>
#include <vector>
namespace PM3D
{
	class CSommetSprite
	{
	public:
		CSommetSprite() = default;
		CSommetSprite(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& coordTex) noexcept
			: m_Position(position)
			, m_CoordTex(coordTex)
		{
		}
	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
		DirectX::XMFLOAT3 m_Position;
		DirectX::XMFLOAT2 m_CoordTex;
	};
	class AfficheurSprite : public Objet3D
	{
	public:
		AfficheurSprite(std::string s = "Sprite1");
		void Draw() override;
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AjouterSprite(std::string NomTexture, int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y);
		size_t AjouterPanneau(const std::string& NomTexture, const DirectX::XMFLOAT3&	_position, float _dx = 0.0f, float _dy = 0.0f);
		void Hide(size_t key) noexcept { tabSprites[key].second = false; }
		void Show(size_t key) noexcept { tabSprites[key].second = true; }
		void Move(size_t key, float newX, float newY) noexcept {
			const float x = newX * 2.0f / pDispositif->GetLargeur() - 1.0f;
			const float y = 1.0f - newY * 2.0f / pDispositif->GetHauteur();
			tabSprites[key].first->matTranslation = DirectX::XMMatrixTranslation(x, y, 0.0f);
		}
		void Rotate(size_t key, float angle) noexcept {
			/*float x = abs(sin(angle) * 200.0f);
			float y = abs(cos(angle) * 200.0f);
			tabSprites[key].first->matScaling = XMMatrixScaling((x + y) * 2.0f / pDispositif->GetLargeur(), (x + y) * 2.0f / pDispositif->GetHauteur(), 1);*/

			const float scaleX = tabSprites[key].first->matScaling._11 / 2;
			const float scaleY = tabSprites[key].first->matScaling._22 / 2;
			tabSprites[key].first->matRotation = DirectX::XMMatrixTranslation(-scaleX, -scaleY, 0.0f) *DirectX::XMMatrixRotationZ(angle)* DirectX::XMMatrixTranslation(scaleX, scaleY, 0.0f);

		}
		void Update(size_t key, float val) noexcept { tabSprites[key].first->val = val; }
	private:
		class CSprite
		{
		public:
			ID3D11ShaderResourceView* pTextureD3D = nullptr;
			DirectX::XMMATRIX matScaling = DirectX::XMMATRIX();
			DirectX::XMMATRIX matRotation = DirectX::XMMATRIX();
			DirectX::XMMATRIX matTranslation = DirectX::XMMATRIX();
			bool bPanneau = false;
			float val = 0.0f;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			CSprite() noexcept
				: bPanneau(false)
				, pTextureD3D(nullptr)
				, val(0)
			{
			}
		}; 
		class CPanneau : public CSprite
		{
		public:
			DirectX::XMFLOAT3 position = DirectX::XMFLOAT3();
			DirectX::XMFLOAT2 dimension = DirectX::XMFLOAT2();
			CPanneau() noexcept
			{
				bPanneau = true;
			}
		};
		static CSommetSprite sommets[6];

		std::string shaderName;
		virtual void InitEffet();

		std::vector<std::pair<std::unique_ptr<CSprite>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
			float percentage;
			DirectX::XMFLOAT3	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

	};
} // namespace PM3D

