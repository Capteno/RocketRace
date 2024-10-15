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
	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
	private:
		XMFLOAT3 m_Position;
		XMFLOAT3 m_Normal;
		XMFLOAT2 m_CoordTex;
	};
} // namespace PM3D
