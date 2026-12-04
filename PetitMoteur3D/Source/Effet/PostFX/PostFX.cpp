#include "stdafx.h"
#include "Effet/PostFX/PostFX.h"

#include "MeshObject/Sommet.h"
#include "Utils/DXCreate.h"

using namespace DirectX;

namespace PM3D
{
	PostFX::PostFX()
	{
		const Sommet sommets[] = {
			Sommet(XMFLOAT3(-1.0f,  1.0f, 0.0f),	XMFLOAT3(), XMFLOAT2(0.0f, 0.0f)), // haut gauche
			Sommet(XMFLOAT3(1.0f,  1.0f, 0.0f),		XMFLOAT3(), XMFLOAT2(1.0f, 0.0f)), // haut droite
			Sommet(XMFLOAT3(1.0f, -1.0f, 0.0f),		XMFLOAT3(), XMFLOAT2(1.0f, 1.0f)), // bas droite
			Sommet(XMFLOAT3(-1.0f, -1.0f, 0.0f),	XMFLOAT3(), XMFLOAT2(0.0f, 1.0f)), // bas gauche
		};

		constexpr uint16_t index_bloc[] = {0,1,2,	0,2,3};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = pDispositif->GetD3DDevice();

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = static_cast<uint32_t>(sizeof(Sommet) * 4);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = sommets;
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_bloc);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_bloc;
		pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);
	}
}