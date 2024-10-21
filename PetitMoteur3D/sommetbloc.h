#pragma once 

using namespace DirectX;

namespace PM3D
{
	class CSommetBloc
	{
	public:
		CSommetBloc() = default;
		CSommetBloc(XMFLOAT3& position, XMFLOAT3& normal, const
			XMFLOAT2& coordTex = XMFLOAT2(0.0f, 0.0f));

		void SetPosition(const XMFLOAT3& position);
		void SetNormal(const XMFLOAT3& normal);
		void SetCoordTex(const XMFLOAT2& coordTex);
		void SetPositionFromBin(const XMFLOAT3& position);
		void SetNormalFromBin(const XMFLOAT3& normal);
		void SetCoordTexFromBin(const XMFLOAT2& coordTex);

		XMFLOAT3 GetPosition() const { return m_Position; }
		XMFLOAT3 GetNormal() const { return m_Normal; }
		XMFLOAT2 GetCoordTex() const { return m_CoordTex; }

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		XMFLOAT3 m_Position;
		XMFLOAT3 m_Normal;
		XMFLOAT2 m_CoordTex;
	};
} // namespace PM3D
