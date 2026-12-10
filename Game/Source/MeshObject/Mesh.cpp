#include "stdafx.h"
#include "MeshObject/Mesh.h"

#include "Core/WindowsEngine.h"
#include "Device/DeviceD3D11.h"

#include <DirectXMath.h>

using namespace DirectX;

namespace RocketRace
{
	Mesh::Mesh(const ILoader& loader)
	{
		ID3D11Device* d3dDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		// SOMMETS
		const size_t vertexCount = loader.GetVertexCount();
		std::vector<Vertex> vertices(vertexCount);
		for (size_t i = 0; i < vertexCount; ++i)
		{
			vertices[i].Set(loader.GetPosition(i), loader.GetNormal(i), loader.GetTexCoord(i));
		}

		InitBoundingBox(vertices);

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(Vertex) * vertexCount),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = vertices.data(),
			};

			vertexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONVERTEXBUFFER);
		}

		// INDEX
		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<uint32_t>(sizeof(uint32_t) * loader.GetIndexCount()),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};
				
			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = loader.GetIndexData(),
			};
				
			indexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONINDEXBUFFER);
		}
			
		// SUBMESHES
		const int submeshCount = loader.GetSubsetCount();
		submeshes.resize(loader.GetSubsetCount());
		std::vector<int> subsetIndex;
		loader.CopySubsetIndex(subsetIndex);

		for (int i = 0; i < submeshCount; ++i)
		{
			submeshes[i].startIndex = subsetIndex[i];
			submeshes[i].indexCount = subsetIndex[i + 1] - subsetIndex[i];
		}

		// MATERIAUX
		materials.reserve(loader.GetMaterialCount() + 1);
		materials.emplace_back(Material());
		for (int32_t i = 0; i < loader.GetMaterialCount(); ++i)
		{
			Material mat;
			loader.GetMaterial(i, mat.textureFileName,
				mat.materialName,
				mat.ambient,
				mat.diffuse,
				mat.specular,
				mat.power);
			materials.push_back(mat);
		}

		// material index
		for (int32_t i = 0; i < loader.GetSubsetCount(); ++i)
		{
			int32_t index;
			for (index = 0; index < materials.size(); ++index)
			{
				if (materials[index].materialName == loader.GetMaterialName(i))
					break;
			}
			if (index >= materials.size()) index = 0; // valeur de défaut
			submeshes[i].materialIndex = index;
		}

		// material texture
		for (uint32_t i = 0; i < materials.size(); ++i)
		{
			if (materials[i].textureFileName.length() > 0)
			{
				const std::wstring ws(materials[i].textureFileName.begin(),
					materials[i].textureFileName.end());
				materials[i].textureD3D = TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
			}
		}

		format = DXGI_FORMAT_R32_UINT;
	}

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

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		std::vector<Vertex> verts{
			// Le dessous du bloc 
			Vertex(point[3], n3, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[2], n3, XMFLOAT2(0.0f, 1.0f)),
			Vertex(point[6], n3, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[5], n3, XMFLOAT2(1.0f, 0.0f)),
			// Le dessus du bloc 
			Vertex(point[0], n2, XMFLOAT2(1.0f, 1.0f)),
			Vertex(point[4], n2, XMFLOAT2(1.0f, 0.0f)),
			Vertex(point[7], n2, XMFLOAT2(0.0f, 0.0f)),
			Vertex(point[1], n2, XMFLOAT2(0.0f, 1.0f))
		};

		mesh.InitBoundingBox(verts);

		uint16_t indexBlock[12] =
		{
			0,1,2, // dessous 
			0,2,3, // dessous 
			5,6,7, // dessus 
			5,7,4 // dessus 
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* d3dDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(Vertex) * verts.size()),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = verts.data(),
			};

			mesh.vertexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONVERTEXBUFFER);
		}

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(indexBlock),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = indexBlock,
			};

			mesh.indexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONINDEXBUFFER);

			mesh.format = DXGI_FORMAT_R16_UINT;
		}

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

		// Calculer les normales 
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

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* d3dDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(verts)),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = verts,
			};

			mesh.vertexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONVERTEXBUFFER);
		}

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(indexBlock),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA initData{
				.pSysMem = indexBlock,
			};

			mesh.indexBuffer = DXCreate::Buffer(d3dDevice, bd, &initData, DXE_CREATIONINDEXBUFFER);

			mesh.format = DXGI_FORMAT_R16_UINT;
		}

		mesh.submeshes.emplace_back(0, 36, 0);

		return mesh;
	}

	void Mesh::InitBoundingBox(const std::vector<Vertex>& vertices)
	{
		constexpr float big = std::numeric_limits<float>::max();
		constexpr float low = std::numeric_limits<float>::lowest();

		aabb = {big, low, big, low, big, low};

		for (const auto& vertex : vertices) {	// creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
			const DirectX::XMFLOAT3& pos = vertex.GetPosition();

			aabb.xMin = std::min(pos.x, aabb.xMin);
			aabb.xMax = std::max(pos.x, aabb.xMax);
			
			aabb.yMin = std::min(pos.y, aabb.yMin);
			aabb.yMax = std::max(pos.y, aabb.yMax);
			
			aabb.zMin = std::min(pos.z, aabb.zMin);
			aabb.zMax = std::max(pos.z, aabb.zMax);
		}
	}
}
