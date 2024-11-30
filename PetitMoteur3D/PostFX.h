#pragma once 
#include "Objet3D.h" 
#include "./Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h" 
#include "Texture.h" 
#include "Sommet.h" 


namespace PM3D
{
	class PostFX : public Objet3D {
	private:
		Sommet* sommets;
		uint16_t* index_bloc;

	protected:
		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			XMFLOAT4	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		PostFX::PostFX()
		{
			std::unique_ptr<Sommet[]> sommets(new Sommet[4]{
				Sommet(XMFLOAT3(-1,  1, 0), XMFLOAT3(), XMFLOAT2(0.0f, 0.0f)), // haut gauche
				Sommet(XMFLOAT3(1,  1, 0), XMFLOAT3(), XMFLOAT2(1.0f, 0.0f)), // haut droite
				Sommet(XMFLOAT3(1, -1, 0),	XMFLOAT3(), XMFLOAT2(1.0f, 1.0f)), // bas droite
				Sommet(XMFLOAT3(-1, -1, 0),	XMFLOAT3(), XMFLOAT2(0.0f, 1.0f)), // bas gauche
				});

			uint16_t index_bloc[6] = { 0,1,2,	0,2,3};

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
			InitData.pSysMem = sommets.get();
			DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pVertexBuffer), 0);

			// Création de l’index buffer et copie des indices 
			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_IMMUTABLE;
			bd.ByteWidth = sizeof(index_bloc);
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = 0;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = index_bloc;
			DXEssayer(pD3DDevice->CreateBuffer(&bd, &InitData, &pIndexBuffer), 0);
		}

		virtual ~PostFX() = default;

		virtual void InitEffet() = 0;

		virtual void Draw() = 0;

		void PostFX::SetupRenderContext(ID3D11DeviceContext* pImmediateContext)
		{
			// Choisir la topologie des primitives 
			pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

			// Source des sommets 
			const UINT stride = sizeof(Sommet);
			const UINT offset = 0;
			pImmediateContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);

			// Source des index 
			pImmediateContext->IASetIndexBuffer(pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

			// input layout des sommets 
			pImmediateContext->IASetInputLayout(pVertexLayout);
		}		
	};
}
