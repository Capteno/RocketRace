#pragma once
#include <string>
#include <vector>
#include <memory>
#include "d3dx11effect.h"
#include "Objet3D.h"
#include "./Dispositif/DispositifD3D11.h"
#include "Texture.h"
#include "afficheurSprite.h"
namespace PM3D
{
	class AfficheurParticule : public Objet3D
	{
	public:
		AfficheurParticule();
		virtual ~AfficheurParticule();
		virtual void Anime(float tempsEcoule) {};
		virtual void Draw();
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		int AjouterPanneau(const std::string& NomTexture, const XMFLOAT3& _position,
			float _dx = 0.0f, float _dy = 0.0f) override;
		void ClearSprites() override{ tabSprites.clear(); }
		void Hide(int key) override { tabSprites[key].second = false; }
		void Show(int key) override { tabSprites[key].second = true; }
	private:
		class CSprite
		{
		public:
			ID3D11ShaderResourceView* pTextureD3D = nullptr;
			XMMATRIX matPosDim;
			bool bPanneau;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			CSprite()
				: bPanneau(false)
				, pTextureD3D(nullptr)
			{
			}
		};
		class CPanneau : public CSprite
		{
		public:
			XMFLOAT3 position;
			XMFLOAT2 dimension;
			CPanneau()
			{
				bPanneau = true;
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



