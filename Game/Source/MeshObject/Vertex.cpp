#include "stdafx.h" 
#include "MeshObject/Vertex.h" 

using namespace DirectX;

namespace RocketRace 
{
	// Definir l’organisation de notre sommet 
	D3D11_INPUT_ELEMENT_DESC Vertex::layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
		D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24,
		D3D11_INPUT_PER_VERTEX_DATA, 0}

	};

	UINT Vertex::numElements = ARRAYSIZE(Vertex::layout);

	Vertex::Vertex(const XMFLOAT3& _position, const XMFLOAT3& _normal, const XMFLOAT2& texCoord /*= XMFLOAT2(0.0f, 0.0f)*/) noexcept
	{
		m_Position = _position;
		m_Normal = _normal;
		m_TexCoord = texCoord;
	}

	void Vertex::Set(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& normal, const DirectX::XMFLOAT2& texCoord) noexcept
	{
		m_Position = position;
		m_Normal = normal;
		m_TexCoord = texCoord;
	}

	void Vertex::SetPosition(const XMFLOAT3& position) noexcept
	{
		m_Position = position;
	}

	void Vertex::SetNormal(const XMFLOAT3& normal) noexcept
	{
		m_Normal = normal;
	}

	void Vertex::SetTexCoord(const XMFLOAT2& texCoord) noexcept
	{
		m_TexCoord = texCoord;
	}

	void Vertex::SetPositionFromBin(const XMFLOAT3& position) noexcept
	{
		m_Position = XMFLOAT3(position.x, position.z, position.y);
	}

	void Vertex::SetNormalFromBin(const XMFLOAT3& normal) noexcept
	{
		m_Normal = XMFLOAT3(normal.x, normal.z, normal.y);
	}

	void Vertex::SetTexCoordFromBin(const XMFLOAT2& texCoord) noexcept
	{
		m_TexCoord = texCoord;
	}
}
