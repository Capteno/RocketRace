#pragma once
#include "Resources/Loader.h"
#include "MeshObject/Vertex.h"

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace RocketRace
{
	struct BoundingBox {
		float xMin, xMax, yMin, yMax, zMin, zMax;
	};

	BoundingBox TransformBox(const BoundingBox& local, DirectX::FXMMATRIX world) noexcept;

	class Material
	{
	public:
		std::string TextureFileName;
		std::string MaterialName;

		ID3D11ShaderResourceView* pTextureD3D;

		DirectX::XMFLOAT4 Ambient;
		DirectX::XMFLOAT4 Diffuse;
		DirectX::XMFLOAT4 Specular;
		float Power;
		bool transparent;
		Material() noexcept
		{
			Ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
			Diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
			Specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
			transparent = false;
			Power = 4;
			pTextureD3D = NULL;
		}
	};

	struct Submesh
	{
		UINT startIndex;     // premier indice dans l'index buffer
		UINT indexCount;     // nombre d'indices
		UINT materialIndex;  // matériau à utiliser
	};

	class Mesh
	{
	public:
		Mesh() = default;
		Mesh(const ILoader& loader);

		Mesh(const Mesh&)				= delete;
		Mesh& operator=(const Mesh&)	= delete;
		Mesh( Mesh&&)					= default;
		Mesh& operator=(Mesh&&)			= default;

		BoundingBox AABB = BoundingBox();

		std::vector<Submesh> submeshes; // Vecteur des submeshes
		std::vector<Material> materials; // Vecteur des matériaux

		ComPtr<ID3D11Buffer> pVertexBuffer;
		ComPtr<ID3D11Buffer> pIndexBuffer;

		DXGI_FORMAT format = DXGI_FORMAT_R32_UINT;

		static Mesh MakeStormMesh(float dx, float dy, float dz);
		static Mesh MakeSkyboxMesh();

	private:
		void InitBoundingBox(const std::vector<Vertex>& vertices);
	};
}