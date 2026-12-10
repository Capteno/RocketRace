#pragma once 

namespace RocketRace
{
	class Vertex
	{
	public:
		Vertex() = default;
		Vertex(const DirectX::XMFLOAT3& newPosition, const DirectX::XMFLOAT3& newNormal, const
			DirectX::XMFLOAT2& newTexCoord = DirectX::XMFLOAT2(0.0f, 0.0f)) noexcept;

		void Set(const DirectX::XMFLOAT3& newPosition, const DirectX::XMFLOAT3& newNormal, const DirectX::XMFLOAT2& newTexCoord) noexcept;
		void SetPosition(const DirectX::XMFLOAT3& newPosition) noexcept;
		void SetNormal(const DirectX::XMFLOAT3& newNormal) noexcept;
		void SetTexCoord(const DirectX::XMFLOAT2& newTexCoord) noexcept;
		void SetPositionFromBin(const DirectX::XMFLOAT3& newPosition) noexcept;
		void SetNormalFromBin(const DirectX::XMFLOAT3& newNormal) noexcept;
		void SetTexCoordFromBin(const DirectX::XMFLOAT2& newTexCoord) noexcept;

		DirectX::XMFLOAT3 GetPosition() const noexcept { return position; }
		DirectX::XMFLOAT3 GetNormal() const noexcept { return normal; }
		DirectX::XMFLOAT2 GetTexCoord() const noexcept { return texCoord; }

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT3 normal;
		DirectX::XMFLOAT2 texCoord;
	};
} // namespace RocketRace
