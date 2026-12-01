#pragma once
#include <string>
#include <vector>
#include <memory>
#include "d3dx11effect.h"
#include "MeshObject/Objet3D.h"
#include "Dispositif/DispositifD3D11.h"
#include "Render/Texture/Texture.h"
#include "UI/AfficheurSprite.h"
#include "Particle/ParticleType.h"

namespace PM3D
{
	class AfficheurParticule : public Objet3D
	{
	public:
		AfficheurParticule();
		virtual ~AfficheurParticule();
		virtual void Anime(float tempsEcoule) noexcept {};
		virtual void Draw();
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AjouterPanneau(const std::string& NomTexture, const XMFLOAT3& _position,
			float _dx = 0.0f, float _dy = 0.0f) override;
		void ClearSprites() noexcept override{ tabSprites.clear(); }
		void Hide(size_t key) noexcept override { tabSprites[key].second = false; }
		void Show(size_t key) noexcept { tabSprites[key].second = true; }
		void UpdateBuffers(ParticleType* m_particleList, int m_currentParticleCount, float m_particleSize) override;
	private:
		class CSprite
		{
		public:
			ID3D11ShaderResourceView* pTextureD3D = nullptr;
			XMMATRIX matPosDim = XMMATRIX();
			XMMATRIX matScaling = XMMATRIX();
			XMMATRIX matTranslation = XMMATRIX();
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
			XMVECTOR position;
			XMFLOAT2 dimension;
			CPanneau() noexcept
			{
				bPanneau = true;
			}
		};

		struct VertexType
		{
			XMFLOAT3 position;
			XMFLOAT2 texture;
			XMFLOAT4 color;
		};
		static CSommetSprite sommets[6];

		virtual void InitEffet();

		std::vector<std::pair<std::unique_ptr<CPanneau>, bool>> tabSprites;

		ID3D11Buffer* m_vertexBuffer, * m_indexBuffer;
		VertexType* m_vertices;
		int m_vertexCount, m_indexCount;

		struct ShadersParams
		{
			XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace PM3D



