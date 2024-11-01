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
	class CBlocEffet1 : public CObjet3D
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

		CSommetBloc* sommets;
		uint16_t* index_bloc;

	public:
		CBlocEffet1(const float dx, const float dy, const float dz,
			CDispositifD3D11* pDispositif_);
		// Destructeur 
		virtual ~CBlocEffet1();
		virtual void Anime(float tempsEcoule);
		void Move(float x, float y, float z);

		void Draw();

		void SetTexture(CTexture* pTexture);
	};

}