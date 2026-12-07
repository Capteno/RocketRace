#include "stdafx.h"
#include "Effects/PostFX/PostFX.h"

#include "Core/WindowsEngine.h"
#include "MeshObject/Vertex.h"
#include "Utils/DXCreate.h"

using namespace DirectX;

namespace RocketRace
{
	PostFX::PostFX()
	{
		const Vertex verts[] = {
			Vertex(XMFLOAT3(-1.0f,  1.0f, 0.0f),	XMFLOAT3(), XMFLOAT2(0.0f, 0.0f)), // haut gauche
			Vertex(XMFLOAT3(1.0f,  1.0f, 0.0f),		XMFLOAT3(), XMFLOAT2(1.0f, 0.0f)), // haut droite
			Vertex(XMFLOAT3(1.0f, -1.0f, 0.0f),		XMFLOAT3(), XMFLOAT2(1.0f, 1.0f)), // bas droite
			Vertex(XMFLOAT3(-1.0f, -1.0f, 0.0f),	XMFLOAT3(), XMFLOAT2(0.0f, 1.0f)), // bas gauche
		};

		constexpr uint16_t index_block[] = {0,1,2,	0,2,3};

		
		pDevice = WindowsEngine::GetInstance().GetDevice();
		ID3D11Device* pD3DDevice = pDevice->GetD3DDevice();

		// Création du vertex buffer et copie des sommets 
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = static_cast<uint32_t>(sizeof(Vertex) * 4);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = verts;
		pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);

		// Création de l’index buffer et copie des indices 
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_IMMUTABLE;
		bd.ByteWidth = sizeof(index_block);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = index_block;
		pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, 0);
	}
}