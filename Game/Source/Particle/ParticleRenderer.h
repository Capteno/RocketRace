#pragma once
#include "UI/SpriteRenderer.h"

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	class ParticleRenderer
	{
	private:
		DeviceD3D11* pDevice = nullptr;

		// Pour l'objet 3D
		ComPtr<ID3D11Buffer> pVertexBuffer;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> pConstantBuffer;

		ID3DX11Effect* pEffect = nullptr;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPass = nullptr;

		ID3D11InputLayout* pVertexLayout = nullptr;

	public:
		ParticleRenderer();
		void Draw();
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
			CSprite() noexcept : bPanel(false), pTextureD3D(nullptr)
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

		static SpriteVertex verts[6];

		virtual void InitEffect();

		std::vector<std::pair<std::unique_ptr<CPanel>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace RocketRace

