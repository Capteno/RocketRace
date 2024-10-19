#pragma once 
#include "Objet3D.h" 
#include "DispositifD3D11.h" 
#include "d3dx11effect.h" 
#include "Texture.h" 
#include "sommetbloc.h" 

namespace PM3D
{
	// Classe : CBloc 
	// BUT : Classe de bloc 
	class CSkybox : public CObjet3D
	{
	private:
		void InitShaders();
		void InitEffet();

		CDispositifD3D11* pDispositif = nullptr;
		ID3D11Buffer* pVertexBuffer = nullptr;
		ID3D11Buffer* pIndexBuffer = nullptr;
		ID3D11VertexShader* pVertexShader = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;
		ID3D11Buffer* pConstantBuffer = nullptr;
		ID3D11PixelShader* pPixelShader = nullptr;

		XMMATRIX matWorld;
		float rotation;

		// Pour les effets
		ID3DX11Effect* pEffet;
		ID3DX11EffectTechnique* pTechnique;
		ID3DX11EffectPass* pPasse;

		ID3D11ShaderResourceView* pTextureD3D;
		ID3D11SamplerState* pSampleState;

		int LatLines;
		int LongLines;

		int NumSphereVertices;
		int NumSphereFaces;


		CSommetBloc* sommets;
		uint32_t* index_bloc;


	public:
		CSkybox(CDispositifD3D11* pDispositif_);

		virtual ~CSkybox();

		virtual void Anime(float tempsEcoule);

		void Draw();

		void SetTexture(CTexture* pTexture);
	};

}