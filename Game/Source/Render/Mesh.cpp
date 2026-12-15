#include "stdafx.h"
#include "Render/Mesh.h"

#include "Core/WindowsEngine.h"
#include "Device/DeviceD3D11.h"
#include "Render/Texture/TextureManager.h"

#include <DirectXMath.h>

using namespace DirectX;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	Mesh::Mesh(const ILoader& loader)
	{
		// ===== Sommets =====
		const size_t vertexCount = loader.GetVertexCount();
		std::vector<Vertex> vertices(vertexCount);
		for (size_t i = 0; i < vertexCount; ++i)
		{
			vertices[i].Set(loader.GetPosition(i), loader.GetNormal(i), loader.GetTexCoord(i));
		}

		InitBoundingBox(vertices);
		CreateBuffers(vertices, loader.GetIndexData(), sizeof(uint32_t) * loader.GetIndexCount(), DXGI_FORMAT_R32_UINT);

		// ===== Submeshes =====
		const int submeshCount = loader.GetSubsetCount();
		submeshes.resize(loader.GetSubsetCount());
		std::vector<int> subsetIndex;
		loader.CopySubsetIndex(subsetIndex);

		for (int i = 0; i < submeshCount; ++i)
		{
			submeshes[i].startIndex = subsetIndex[i];
			submeshes[i].indexCount = subsetIndex[i + 1] - subsetIndex[i];
		}

		// ===== Matériaux =====
		materials.reserve(loader.GetMaterialCount() + 1);
		materials.emplace_back(Material());

		for (int32_t i = 0; i < loader.GetMaterialCount(); ++i)
		{
			Material mat;
			loader.GetMaterial(i, mat.textureFileName, mat.materialName, mat.ambient, mat.diffuse, mat.specular, mat.power);
			materials.push_back(mat);
		}

		// ===== Index de matériau des submeshes =====
		for (int32_t i = 0; i < loader.GetSubsetCount(); ++i)
		{
			int32_t index;
			for (index = 0; index < materials.size(); ++index)
			{
				if (materials[index].materialName == loader.GetMaterialName(i))
				{
					break;
				}
			}

			if (index >= materials.size())
			{
				index = 0; // matériau par défaut
			}

			submeshes[i].materialIndex = index;
		}

		// ===== Textures des matériaux =====
		for (uint32_t i = 0; i < materials.size(); ++i)
		{
			if (materials[i].textureFileName.length() > 0)
			{
				const std::wstring ws(materials[i].textureFileName.begin(), materials[i].textureFileName.end());

				materials[i].textureD3D = TextureManager::GetInstance().Get(ws.c_str())->GetD3DTexture();
			}
		}
	}

	// ==================================================================================================================================================== //
	// ================================================================ MESHES PROCÉDURAUX ================================================================ //
	// ==================================================================================================================================================== //

	Mesh Mesh::MakeStormMesh(float dx, float dy, float dz)
	{
		Mesh mesh;

		// Les points
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx, dy, 0),
		XMFLOAT3(dx, dy, 0),
		XMFLOAT3(dx, -dy, 0),
		XMFLOAT3(-dx, -dy, 0),
		XMFLOAT3(-dx, dy, 2 * dz),
		XMFLOAT3(-dx, -dy, 2 * dz),
		XMFLOAT3(dx, -dy, 2 * dz),
		XMFLOAT3(dx, dy, 2 * dz)
		};

		// Normales
		XMFLOAT3 nDown(0.0f, -1.0f, 0.0f); // dessous
		XMFLOAT3 nUp(0.0f, 1.0f, 0.0f); // dessus

		std::vector<Vertex> verts{
			// Le dessus du bloc
			Vertex(point[3], nUp, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[2], nUp, XMFLOAT2(0.0f, 1.0f)),
			Vertex(point[6], nUp, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[5], nUp, XMFLOAT2(1.0f, 0.0f)),
			// Le dessous du bloc
			Vertex(point[0], nDown, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[4], nDown, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[7], nDown, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[1], nDown, XMFLOAT2(0.0f, 1.0f))
		};

		mesh.InitBoundingBox(verts);

		uint16_t indexBlock[12] =
		{
			0,1,2, // dessus
			0,2,3, // dessus
			5,6,7, // dessous
			5,7,4 // dessous
		};

		mesh.CreateBuffers(verts, indexBlock, sizeof(indexBlock), DXGI_FORMAT_R16_UINT);

		mesh.submeshes.emplace_back(0, 12, 0);

		return mesh;
	}

	Mesh Mesh::MakeSkyboxMesh()
	{
		Mesh mesh;

		// Les points
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-10.f,  10.f, -10.f),
		XMFLOAT3( 10.f,  10.f, -10.f),
		XMFLOAT3( 10.f, -10.f, -10.f),
		XMFLOAT3(-10.f, -10.f, -10.f),
		XMFLOAT3(-10.f,  10.f,  10.f),
		XMFLOAT3(-10.f, -10.f,  10.f),
		XMFLOAT3( 10.f, -10.f,  10.f),
		XMFLOAT3( 10.f,  10.f,  10.f)
		};

		// Normales
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite

		Vertex verts[24] =
		{
			// Le devant du bloc
			Vertex(point[0], n0, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[1], n0, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[2], n0, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[3], n0, XMFLOAT2(0.0f, 1.0f)),
			// L’arrière du bloc
			Vertex(point[4], n1, XMFLOAT2(0.0f, 1.0f)),
			Vertex(point[5], n1, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[6], n1, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[7], n1, XMFLOAT2(1.0f, 1.0f)),
			// Le dessous du bloc
			Vertex(point[3], n2, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[2], n2, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[6], n2, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[5], n2, XMFLOAT2(0.0f, 1.0f)),
			// Le dessus du bloc
			Vertex(point[0], n3, XMFLOAT2(0.0f, 1.0f)),
			Vertex(point[4], n3, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[7], n3, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[1], n3, XMFLOAT2(1.0f, 1.0f)),
			// La face gauche
			Vertex(point[0], n4, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[3], n4, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[5], n4, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[4], n4, XMFLOAT2(0.0f, 1.0f)),
			// La face droite
			Vertex(point[1], n5, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[7], n5, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[6], n5, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[2], n5, XMFLOAT2(0.0f, 1.0f))
		};

		uint16_t indexBlock[36] =
		{
			2,1,0, // devant
			3,2,0, // devant
			7,6,5, // arrière
			4,7,5, // arrière
			10,9,8, // dessous
			11,10,8, // dessous
			15,14,13, // dessus
			12,15,13, // dessus
			17,16,19, // gauche
			18,17,19, // gauche
			22,21,20, // droite
			23,22,20 // droite
		};

		mesh.CreateBuffers(verts, indexBlock, sizeof(indexBlock), DXGI_FORMAT_R16_UINT);

		mesh.submeshes.emplace_back(0, 36, 0);

		return mesh;
	}

	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	void Mesh::InitBoundingBox(const std::vector<Vertex>& vertices)
	{
		constexpr float big = std::numeric_limits<float>::max();
		constexpr float low = std::numeric_limits<float>::lowest();

		aabb = {big, low, big, low, big, low};

		// AABB de l'objet : coordonnées minimales et maximales de ses sommets
		for (const auto& vertex : vertices)
		{
			const DirectX::XMFLOAT3& pos = vertex.GetPosition();

			aabb.xMin = std::min(pos.x, aabb.xMin);
			aabb.xMax = std::max(pos.x, aabb.xMax);

			aabb.yMin = std::min(pos.y, aabb.yMin);
			aabb.yMax = std::max(pos.y, aabb.yMax);

			aabb.zMin = std::min(pos.z, aabb.zMin);
			aabb.zMax = std::max(pos.z, aabb.zMax);
		}
	}

	// Tampons immuables des sommets et des indices (16 ou 32 bits selon indexFormat)
	void Mesh::CreateBuffers(std::span<const Vertex> vertices, const void* indices, size_t indexBytes, DXGI_FORMAT indexFormat)
	{
		ID3D11Device* d3dDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		const D3D11_BUFFER_DESC vertexDesc{
			.ByteWidth = static_cast<UINT>(vertices.size_bytes()),	// D3D11 attend un UINT
			.Usage = D3D11_USAGE_IMMUTABLE,
			.BindFlags = D3D11_BIND_VERTEX_BUFFER,
		};
		const D3D11_SUBRESOURCE_DATA vertexData{ .pSysMem = vertices.data() };
		vertexBuffer = DXCreate::Buffer(d3dDevice, vertexDesc, &vertexData);

		const D3D11_BUFFER_DESC indexDesc{
			.ByteWidth = static_cast<UINT>(indexBytes),
			.Usage = D3D11_USAGE_IMMUTABLE,
			.BindFlags = D3D11_BIND_INDEX_BUFFER,
		};
		const D3D11_SUBRESOURCE_DATA indexData{ .pSysMem = indices };
		indexBuffer = DXCreate::Buffer(d3dDevice, indexDesc, &indexData);

		format = indexFormat;
	}
}
