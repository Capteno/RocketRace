#include "StdAfx.h" 
#include "sommetbloc.h" 

namespace PM3D 
{
	// Definir l’organisation de notre sommet 
	D3D11_INPUT_ELEMENT_DESC CSommetBloc::layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24,
		D3D11_INPUT_PER_VERTEX_DATA, 0}

	};

	UINT CSommetBloc::numElements = ARRAYSIZE(CSommetBloc::layout);
	CSommetBloc::CSommetBloc(XMFLOAT3& _position, XMFLOAT3& _normal, const XMFLOAT2& coordTex /*= XMFLOAT2(0.0f, 0.0f)*/)
	{
		m_Position = _position;
		m_Normal = _normal;
		m_CoordTex = coordTex;
	}
}
