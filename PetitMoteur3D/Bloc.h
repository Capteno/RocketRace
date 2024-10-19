#pragma once 
#include "Objet3D.h" 
#include "DispositifD3D11.h" 
namespace PM3D
{

	

	// Classe : CBloc 
	// BUT : Classe de bloc 
	class CBloc : public CObjet3D
	{
	private:
		void InitShaders();

		CDispositifD3D11* pDispositif = nullptr;
		ID3D11Buffer* pVertexBuffer = nullptr;
		ID3D11Buffer* pIndexBuffer = nullptr;
		ID3D11VertexShader* pVertexShader = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;
		ID3D11Buffer* pConstantBuffer = nullptr;
		ID3D11PixelShader* pPixelShader = nullptr;

		XMMATRIX matWorld;
		float rotation;

	public:
		CBloc(const float dx, const float dy, const float dz,
			CDispositifD3D11* pDispositif_);
		// Destructeur 
		virtual ~CBloc();
		virtual void Anime(float tempsEcoule);

		void Draw();
	};

}

