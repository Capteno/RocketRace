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

	Vertex::Vertex(const XMFLOAT3& newPosition, const XMFLOAT3& newNormal, const XMFLOAT2& newTexCoord /*= XMFLOAT2(0.0f, 0.0f)*/) noexcept :
		position{newPosition},
		normal{newNormal},
		texCoord{newTexCoord} 
	{
	}

	void Vertex::Set(const DirectX::XMFLOAT3& newPosition, const DirectX::XMFLOAT3& newNormal, const DirectX::XMFLOAT2& newTexCoord) noexcept
	{
		position = newPosition;
		normal = newNormal;
		texCoord = newTexCoord;
	}

	void Vertex::SetPosition(const XMFLOAT3& newPosition) noexcept
	{
		position = newPosition;
	}

	void Vertex::SetNormal(const XMFLOAT3& newNormal) noexcept
	{
		normal = newNormal;
	}

	void Vertex::SetTexCoord(const XMFLOAT2& newTexCoord) noexcept
	{
		texCoord = newTexCoord;
	}

	void Vertex::SetPositionFromBin(const XMFLOAT3& newPosition) noexcept
	{
		position = XMFLOAT3(newPosition.x, newPosition.z, newPosition.y);
	}

	void Vertex::SetNormalFromBin(const XMFLOAT3& newNormal) noexcept
	{
		normal = XMFLOAT3(newNormal.x, newNormal.z, newNormal.y);
	}

	void Vertex::SetTexCoordFromBin(const XMFLOAT2& newTexCoord) noexcept
	{
		texCoord = newTexCoord;
	}
}
