#pragma once 

using namespace DirectX;

namespace PM3D
{
	class Sommet
	{
	public:
		Sommet() = default;
		Sommet(const XMFLOAT3& position, const XMFLOAT3& normal, const
			XMFLOAT2& coordTex = XMFLOAT2(0.0f, 0.0f)) noexcept;

		void SetPosition(const XMFLOAT3& position) noexcept;
		void SetNormal(const XMFLOAT3& normal) noexcept;
		void SetCoordTex(const XMFLOAT2& coordTex) noexcept;
		void SetPositionFromBin(const XMFLOAT3& position) noexcept;
		void SetNormalFromBin(const XMFLOAT3& normal) noexcept;
		void SetCoordTexFromBin(const XMFLOAT2& coordTex) noexcept;

		XMFLOAT3 GetPosition() const noexcept { return m_Position; }
		XMFLOAT3 GetNormal() const noexcept { return m_Normal; }
		XMFLOAT2 GetCoordTex() const noexcept { return m_CoordTex; }

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		XMFLOAT3 m_Position;
		XMFLOAT3 m_Normal;
		XMFLOAT2 m_CoordTex;
	};
} // namespace PM3D
