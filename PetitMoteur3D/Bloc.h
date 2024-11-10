#pragma once 
#include "Objet3D.h" 
#include "DispositifD3D11.h" 
#include "d3dx11effect.h" 
#include "Texture.h" 
#include "Sommet.h" 


namespace PM3D
{
	// Classe : CBloc 
	// BUT : Classe de bloc 
	class Bloc : public Objet3D {
	private:
		void InitShaders();
		void InitEffet();
		DispositifD3D11* pDispositif = nullptr;
		ID3D11Buffer* pVertexBuffer = nullptr;
		ID3D11Buffer* pIndexBuffer = nullptr;
		ID3D11VertexShader* pVertexShader = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;
		ID3D11Buffer* pConstantBuffer = nullptr;
		ID3D11PixelShader* pPixelShader = nullptr;

		float rotation;

		// Pour les effets
		ID3DX11Effect* pEffet;
		ID3DX11EffectTechnique* pTechnique;
		ID3DX11EffectPass* pPasse;

		ID3D11ShaderResourceView* pTextureD3D;
		ID3D11SamplerState* pSampleState;

		Sommet* sommets;
		uint16_t* index_bloc;

	public:
		Bloc(const float dx, const float dy, const float dz, DispositifD3D11* pDispositif_);
		virtual ~Bloc();

		virtual void Anime(float tempsEcoule);
		
		void Move(float x, float y, float z);
		
		void Draw();

		void SetTexture(Texture* pTexture);
	};

}