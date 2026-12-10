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
		DeviceD3D11* device = nullptr;

		// Pour l'objet 3D
		ComPtr<ID3D11Buffer> vertexBuffer;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> constantBuffer;

		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectTechnique* technique = nullptr;
		ID3DX11EffectPass* pass = nullptr;
		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;

		ID3D11InputLayout* vertexLayout = nullptr;

	public:
		ParticleRenderer();
		void Draw();
		void SetPosDim(int requestedX, int requestedY, int requestedDx = 0, int requestedDy = 0);
		size_t AddPanel(const std::string& textureName, const DirectX::XMFLOAT3& position, float requestedDx = 0.0f, float requestedDy = 0.0f);
		void ClearSprites() noexcept { tabSprites.clear(); }
		void Hide(size_t key) noexcept { tabSprites[key].second = false; }
		void Show(size_t key) noexcept { tabSprites[key].second = true; }
	private:
		class Sprite
		{
		public:
			ID3D11ShaderResourceView* textureD3D = nullptr;
			DirectX::XMMATRIX matPosDim = DirectX::XMMATRIX();
			DirectX::XMMATRIX matScaling = DirectX::XMMATRIX();
			DirectX::XMMATRIX matTranslation = DirectX::XMMATRIX();
			bool isPanel = false;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			Sprite() noexcept : isPanel(false), textureD3D(nullptr)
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

		static SpriteVertex verts[6];

		virtual void InitEffect();

		std::vector<std::pair<std::unique_ptr<Panel>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
		};

	};
} // namespace RocketRace

