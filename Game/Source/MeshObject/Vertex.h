#pragma once 

namespace RocketRace
{
	class Vertex
	{
	public:
		Vertex() = default;
		Vertex(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& normal, const
			DirectX::XMFLOAT2& texCoord = DirectX::XMFLOAT2(0.0f, 0.0f)) noexcept;

		void Set(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& normal, const DirectX::XMFLOAT2& texCoord) noexcept;
		void SetPosition(const DirectX::XMFLOAT3& position) noexcept;
		void SetNormal(const DirectX::XMFLOAT3& normal) noexcept;
		void SetTexCoord(const DirectX::XMFLOAT2& texCoord) noexcept;
		void SetPositionFromBin(const DirectX::XMFLOAT3& position) noexcept;
		void SetNormalFromBin(const DirectX::XMFLOAT3& normal) noexcept;
		void SetTexCoordFromBin(const DirectX::XMFLOAT2& texCoord) noexcept;

		DirectX::XMFLOAT3 GetPosition() const noexcept { return m_Position; }
		DirectX::XMFLOAT3 GetNormal() const noexcept { return m_Normal; }
		DirectX::XMFLOAT2 GetTexCoord() const noexcept { return m_TexCoord; }

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		DirectX::XMFLOAT3 m_Position;
		DirectX::XMFLOAT3 m_Normal;
		DirectX::XMFLOAT2 m_TexCoord;
	};
} // namespace RocketRace
