#pragma once 
#include "Device/DeviceD3D11.h"
#include "MeshObject/Vertex.h"

namespace RocketRace
{
	class PostFX {
	protected:
		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMFLOAT4	padding;			// Ne sert à rien, garanti le multiple de 16
		};

		DeviceD3D11* pDevice = nullptr;

		// Pour l'objet 3D
		ComPtr<ID3D11Buffer> pVertexBuffer;
		ComPtr<ID3D11Buffer> pIndexBuffer;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> pConstantBuffer;

		ID3DX11Effect* pEffect = nullptr;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPass = nullptr;

		ID3D11InputLayout* pVertexLayout = nullptr;

	public:
		PostFX();

		virtual ~PostFX() = default;

		virtual void InitEffect() = 0;

		virtual void Draw() = 0;

		void SetupRenderContext(ID3D11DeviceContext* ctx)
		{
			// Choisir la topologie des primitives 
			ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

			// Source des sommets 
			constexpr UINT stride = sizeof(Vertex);
			constexpr UINT offset = 0;
			ctx->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

			// Source des index 
			ctx->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

			// input layout des sommets 
			ctx->IASetInputLayout(pVertexLayout);
		}		
	};
}
