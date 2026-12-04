#pragma once 

namespace PM3D
{
	class Sommet
	{
	public:
		Sommet() = default;
		Sommet(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& normal, const
			DirectX::XMFLOAT2& coordTex = DirectX::XMFLOAT2(0.0f, 0.0f)) noexcept;

		void SetPosition(const DirectX::XMFLOAT3& position) noexcept;
		void SetNormal(const DirectX::XMFLOAT3& normal) noexcept;
		void SetCoordTex(const DirectX::XMFLOAT2& coordTex) noexcept;
		void SetPositionFromBin(const DirectX::XMFLOAT3& position) noexcept;
		void SetNormalFromBin(const DirectX::XMFLOAT3& normal) noexcept;
		void SetCoordTexFromBin(const DirectX::XMFLOAT2& coordTex) noexcept;

		DirectX::XMFLOAT3 GetPosition() const noexcept { return m_Position; }
		DirectX::XMFLOAT3 GetNormal() const noexcept { return m_Normal; }
		DirectX::XMFLOAT2 GetCoordTex() const noexcept { return m_CoordTex; }

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		DirectX::XMFLOAT3 m_Position;
		DirectX::XMFLOAT3 m_Normal;
		DirectX::XMFLOAT2 m_CoordTex;
	};
} // namespace PM3D
