#pragma once
#include <string>
#include <vector>
#include <memory>
#include "d3dx11effect.h"
#include "Objet3D.h"
#include "./Dispositif/DispositifD3D11.h"
#include "Texture.h"
namespace PM3D
{
	class CSommetSprite
	{
	public:
		CSommetSprite() = default;
		CSommetSprite(const XMFLOAT3& position, const XMFLOAT2& coordTex)
			: m_Position(position)
			, m_CoordTex(coordTex)
		{
		}
	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
		XMFLOAT3 m_Position;
		XMFLOAT2 m_CoordTex;
	};
	class AfficheurSprite : public Objet3D
	{
	public:
		AfficheurSprite();
		virtual ~AfficheurSprite();
		virtual void Anime(float tempsEcoule) {};
		virtual void Draw();
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		int AjouterSprite(std::string NomTexture, int _x, int _y, int _dx = 0, int _dy = 0) override;
		int AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y)override;
		void Hide(int key) override { tabSprites[key].second = false; }
		void Show(int key) override { tabSprites[key].second = true; }
	private:
		class CSprite
		{
		public:
			ID3D11ShaderResourceView* pTextureD3D = nullptr;
			XMMATRIX matPosDim;
			bool bPanneau;
			CSprite()
				: bPanneau(false)
				, pTextureD3D(nullptr)
			{
			}
		};
		static CSommetSprite sommets[6];

		virtual void InitEffet();

		std::vector<std::pair<std::unique_ptr<CSprite>, bool>> tabSprites;

		struct ShadersParams
		{
			XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace PM3D



