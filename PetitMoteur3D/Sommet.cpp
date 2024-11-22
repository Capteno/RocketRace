#include "stdafx.h" 
#include "Sommet.h" 

namespace PM3D 
{
	// Definir l’organisation de notre sommet 
	D3D11_INPUT_ELEMENT_DESC Sommet::layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24,
		D3D11_INPUT_PER_VERTEX_DATA, 0}

	};

	UINT Sommet::numElements = ARRAYSIZE(Sommet::layout);

	Sommet::Sommet(XMFLOAT3& _position, XMFLOAT3& _normal, const XMFLOAT2& coordTex /*= XMFLOAT2(0.0f, 0.0f)*/)
	{
		m_Position = _position;
		m_Normal = _normal;
		m_CoordTex = coordTex;
	}

	void Sommet::SetPosition(const XMFLOAT3& position)
	{
		m_Position = position;
	}

	void Sommet::SetNormal(const XMFLOAT3& normal)
	{
		m_Normal = normal;
	}

	void Sommet::SetCoordTex(const XMFLOAT2& coordTex)
	{
		m_CoordTex = coordTex;
	}

	void Sommet::SetPositionFromBin(const XMFLOAT3& position)
	{
		m_Position = XMFLOAT3(position.x, position.z, position.y);
	}

	void Sommet::SetNormalFromBin(const XMFLOAT3& normal)
	{
		m_Normal = XMFLOAT3(normal.x, normal.z, normal.y);
	}

	void Sommet::SetCoordTexFromBin(const XMFLOAT2& coordTex)
	{
		m_CoordTex = coordTex;
	}
}
