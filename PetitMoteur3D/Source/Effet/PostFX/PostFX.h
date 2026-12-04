#pragma once 
#include "MeshObject/Objet3D.h"
#include "MeshObject/Sommet.h"
#include "Utils/DXCreate.h"

namespace PM3D
{
	class PostFX : public Objet3D {
	protected:
		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMFLOAT4	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		PostFX();

		virtual ~PostFX() = default;

		virtual void InitEffet() = 0;

		virtual void Draw() = 0;

		void SetupRenderContext(ID3D11DeviceContext* pImmediateContext)
		{
			// Choisir la topologie des primitives 
			pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

			// Source des sommets 
			constexpr UINT stride = sizeof(Sommet);
			constexpr UINT offset = 0;
			pImmediateContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

			// Source des index 
			pImmediateContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

			// input layout des sommets 
			pImmediateContext->IASetInputLayout(pVertexLayout.Get());
		}		
	};
}
