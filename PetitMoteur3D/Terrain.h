#pragma once
#include "Objet3D.h"
#include "Sommet.h"
#include "DispositifD3D11.h"
#include "d3dx11effect.h"
#include "resource.h"
#include "Texture.h" 

namespace PM3D
{
	// Classe : CTerrain
	// BUT : Classe de bloc
	class Terrain : public Objet3D
	{
	public:
		Terrain(DispositifD3D11* pDispositif_);
		// Destructeur
		virtual ~Terrain();
		virtual void Anime(float tempsEcoule);
		void Draw();
		void Terrain::SetTexture(Texture* pTexture, Texture* pTexture_2, Texture* pTexture_3);
	private:
		void Terrain::ReadMesh();
		void Terrain::ReadMesh2();
		void Terrain::InitEffet();

		DispositifD3D11* pDispositif;
		ID3D11Buffer* pVertexBuffer;
		ID3D11Buffer* pIndexBuffer;
		ID3D11VertexShader* pVertexShader;
		ID3D11InputLayout* pVertexLayout;
		ID3D11Buffer* pConstantBuffer;
		ID3D11PixelShader* pPixelShader;
		// Pour les effets
		ID3DX11Effect* pEffet;
		ID3DX11EffectTechnique* pTechnique;
		ID3DX11EffectPass* pPasse;
		XMMATRIX matWorld;

		ID3D11ShaderResourceView* pTextureD3D;
		ID3D11ShaderResourceView* pTextureD3D_2;
		ID3D11ShaderResourceView* pTextureD3D_3;
		ID3D11SamplerState* pSampleState;
		float rotation;
		void InitShaders();
		

		int M;
		int nSommets;
		int nPolygones;

		Sommet* sommets;
		uint32_t* index_bloc;
	};
}
