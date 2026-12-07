#pragma once
#include "Device/DeviceD3D11.h"

#include <memory>
#include <string>
#include <vector>
namespace RocketRace
{
	class SpriteVertex
	{
	public:
		SpriteVertex() = default;
		SpriteVertex(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& texCoord) noexcept
			: m_Position(position)
			, m_TexCoord(texCoord)
		{
		}

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
		DirectX::XMFLOAT3 m_Position;
		DirectX::XMFLOAT2 m_TexCoord;
	};

	class SpriteRenderer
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
		SpriteRenderer(std::string s = "Sprite1");
		void Draw();
		void SetPosDim(int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AddSprite(std::string TextureName, int _x, int _y, int _dx = 0, int _dy = 0);
		size_t AddSpriteText(ID3D11ShaderResourceView* pTexture, int _x, int _y);
		size_t AddPanel(const std::string& TextureName, const DirectX::XMFLOAT3&	_position, float _dx = 0.0f, float _dy = 0.0f);
		void Hide(size_t key) noexcept { tabSprites[key].second = false; }
		void Show(size_t key) noexcept { tabSprites[key].second = true; }
		void Move(size_t key, float newX, float newY) noexcept {
			const float x = newX * 2.0f / pDevice->GetWidth() - 1.0f;
			const float y = 1.0f - newY * 2.0f / pDevice->GetHeight();
			tabSprites[key].first->matTranslation = DirectX::XMMatrixTranslation(x, y, 0.0f);
		}
		void Rotate(size_t key, float angle) noexcept {
			/*float x = abs(sin(angle) * 200.0f);
			float y = abs(cos(angle) * 200.0f);
			tabSprites[key].first->matScaling = XMMatrixScaling((x + y) * 2.0f / pDevice->GetWidth(), (x + y) * 2.0f / pDevice->GetHeight(), 1);*/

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
			bool bPanel = false;
			float val = 0.0f;
			//Attributs pertinents uniquement pout les panneaux
			/*XMFLOAT3 position;
			XMFLOAT2 dimension;*/
			CSprite() noexcept
				: bPanel(false)
				, pTextureD3D(nullptr)
				, val(0)
			{
			}
		}; 

		class CPanel : public CSprite
		{
		public:
			DirectX::XMFLOAT3 position = DirectX::XMFLOAT3();
			DirectX::XMFLOAT2 dimension = DirectX::XMFLOAT2();
			CPanel() noexcept
			{
				bPanel = true;
			}
		};

		static SpriteVertex verts[6];

		std::string shaderName;
		virtual void InitEffect();

		std::vector<std::pair<std::unique_ptr<CSprite>, bool>> tabSprites;

		struct ShadersParams
		{
			DirectX::XMMATRIX matWVP; // la matrice totale
			float percentage;
			DirectX::XMFLOAT3	padding;			// Ne sert à rien, garanti le multiple de 16
		};

	};
} // namespace RocketRace

