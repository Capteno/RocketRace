#pragma once 
#include "Objet3D.h" 
#include "./Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h" 
#include "Texture.h" 
#include "Sommet.h" 

#include <memory>

namespace PM3D
{
	class Skybox : public Objet3D {
	private:
		void InitEffet();
		DispositifD3D11* pDispositif = nullptr;
		ID3D11Buffer* pVertexBuffer = nullptr;
		ID3D11Buffer* pIndexBuffer = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;
		ID3D11Buffer* pConstantBuffer = nullptr;

		// Pour les effets
		ID3DX11Effect* pEffet;
		ID3DX11EffectTechnique* pTechnique;
		ID3DX11EffectPass* pPasse;

		ID3D11ShaderResourceView* pTextureD3D;
		ID3D11SamplerState* pSampleState;

		Sommet* sommets;
		uint16_t* index_bloc;

	public:
		Skybox(const float dx, const float dy, const float dz, DispositifD3D11* pDispositif_);
		virtual ~Skybox() override;

		virtual void Anime(float tempsEcoule);

		void Draw();

		void SetTexture(Texture* pTexture);
	};
}