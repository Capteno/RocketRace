#pragma once
#include "MeshObject/BoundingBox.h"
#include "MeshObject/Material.h"
#include "Resources/ILoader.h"
#include "MeshObject/Vertex.h"

#include <span>

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace RocketRace
{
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

		BoundingBox aabb = BoundingBox();

		std::vector<Submesh> submeshes; // Vecteur des submeshes
		std::vector<Material> materials; // Vecteur des matériaux

		ComPtr<ID3D11Buffer> vertexBuffer;
		ComPtr<ID3D11Buffer> indexBuffer;

		DXGI_FORMAT format = DXGI_FORMAT_R32_UINT;

		static Mesh MakeStormMesh(float dx, float dy, float dz);
		static Mesh MakeSkyboxMesh();

	private:
		void InitBoundingBox(const std::vector<Vertex>& vertices);
		void CreateBuffers(std::span<const Vertex> vertices, const void* indices, size_t indexBytes, DXGI_FORMAT indexFormat);
	};
}