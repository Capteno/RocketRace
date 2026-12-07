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
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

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

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = vertices.data(),
			};

			pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		}

		// INDEX
		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<uint32_t>(sizeof(uint32_t) * loader.GetIndexCount()),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};
				
			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = loader.GetIndexData(),
			};
				
			pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONINDEXBUFFER);
		}
			
		// SUBMESHES
		const int SubmeshCount = loader.GetSubsetCount();
		submeshes.resize(loader.GetSubsetCount());
		std::vector<int> SubsetIndex;
		loader.CopySubsetIndex(SubsetIndex);

		for (int i = 0; i < SubmeshCount; ++i)
		{
			submeshes[i].startIndex = SubsetIndex[i];
			submeshes[i].indexCount = SubsetIndex[i + 1] - SubsetIndex[i];
		}

		// MATERIAUX
		materials.reserve(loader.GetMaterialCount() + 1);
		materials.emplace_back(Material());
		for (int32_t i = 0; i < loader.GetMaterialCount(); ++i)
		{
			Material mat;
			loader.GetMaterial(i, mat.TextureFileName,
				mat.MaterialName,
				mat.Ambient,
				mat.Diffuse,
				mat.Specular,
				mat.Power);
			materials.push_back(mat);
		}

		// material index
		for (int32_t i = 0; i < loader.GetSubsetCount(); ++i)
		{
			int32_t index;
			for (index = 0; index < materials.size(); ++index)
			{
				if (materials[index].MaterialName == loader.GetMaterialName(i))
					break;
			}
			if (index >= materials.size()) index = 0; // valeur de défaut
			submeshes[i].materialIndex = index;
		}

		// material texture
		for (uint32_t i = 0; i < materials.size(); ++i)
		{
			if (materials[i].TextureFileName.length() > 0)
			{
				const std::wstring ws(materials[i].TextureFileName.begin(),
					materials[i].TextureFileName.end());
				materials[i].pTextureD3D = TextureManager::GetInstance().GetNewTexture(ws.c_str())->GetD3DTexture();
			}
		}

		format = DXGI_FORMAT_R32_UINT;
	}

	void Mesh::MakeBoxMesh(float dx, float dy, float dz)
	{
		// Les points 
		XMFLOAT3 point[8] =
		{
		XMFLOAT3(-dx, dy, -dz),
		XMFLOAT3(dx, dy, -dz),
		XMFLOAT3(dx, -dy, -dz),
		XMFLOAT3(-dx, -dy, -dz),
		XMFLOAT3(-dx, dy, dz),
		XMFLOAT3(-dx, -dy, dz),
		XMFLOAT3(dx, -dy, dz),
		XMFLOAT3(dx, dy, dz)
		};

		// Calculer les normales 
		XMFLOAT3 n0(0.0f, 0.0f, -1.0f); // devant 
		XMFLOAT3 n1(0.0f, 0.0f, 1.0f); // arrière 
		XMFLOAT3 n2(0.0f, -1.0f, 0.0f); // dessous 
		XMFLOAT3 n3(0.0f, 1.0f, 0.0f); // dessus 
		XMFLOAT3 n4(-1.0f, 0.0f, 0.0f); // face gauche 
		XMFLOAT3 n5(1.0f, 0.0f, 0.0f); // face droite 

		std::vector<Vertex> verts{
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

		InitBoundingBox(verts);

		uint16_t index_block[36] =
		{
			0,1,2, // devant 
			0,2,3, // devant 
			5,6,7, // arrière 
			5,7,4, // arrière 
			8,9,10, // dessous 
			8,10,11, // dessous 
			13,14,15, // dessus 
			13,15,12, // dessus 
			19,16,17, // gauche 
			19,17,18, // gauche 
			20,21,22, // droite 
			20,22,23 // droite 
		};
		
		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(Vertex) * verts.size()),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = verts.data(),
			};

			pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		}

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(index_block),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = index_block,
			};

			pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONINDEXBUFFER);

			format = DXGI_FORMAT_R16_UINT;
		}

		submeshes.emplace_back(0, 36, 0);
	}

	void Mesh::MakeStormMesh(float dx, float dy, float dz)
	{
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

		InitBoundingBox(verts);

		uint16_t index_block[12] =
		{
			0,1,2, // dessous 
			0,2,3, // dessous 
			5,6,7, // dessus 
			5,7,4 // dessus 
		};

		// Création du vertex buffer et copie des sommets 
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(Vertex) * verts.size()),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = verts.data(),
			};

			pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		}

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(index_block),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = index_block,
			};

			pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONINDEXBUFFER);

			format = DXGI_FORMAT_R16_UINT;
		}

		submeshes.emplace_back(0, 12, 0);
	}

	void Mesh::MakeSkyboxMesh()
	{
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

		uint16_t index_block[36] =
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
		ID3D11Device* pD3DDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = static_cast<UINT>(sizeof(verts)),	// D3D11 attend un UINT
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_VERTEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = verts,
			};

			pVertexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONVERTEXBUFFER);
		}

		{
			D3D11_BUFFER_DESC bd{
				.ByteWidth = sizeof(index_block),
				.Usage = D3D11_USAGE_IMMUTABLE,
				.BindFlags = D3D11_BIND_INDEX_BUFFER,
				.CPUAccessFlags = 0,
			};

			D3D11_SUBRESOURCE_DATA InitData{
				.pSysMem = index_block,
			};

			pIndexBuffer = DXCreate::Buffer(pD3DDevice, bd, &InitData, DXE_CREATIONINDEXBUFFER);

			format = DXGI_FORMAT_R16_UINT;
		}

		submeshes.emplace_back(0, 36, 0);
	}

	void Mesh::InitBoundingBox(const std::vector<Vertex>& vertices)
	{
		constexpr float big = std::numeric_limits<float>::max();
		constexpr float low = std::numeric_limits<float>::lowest();

		AABB = {big, low, big, low, big, low};

		for (const auto& vertex : vertices) {	// creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
			const DirectX::XMFLOAT3& pos = vertex.GetPosition();

			AABB.xMin = std::min(pos.x, AABB.xMin);
			AABB.xMax = std::max(pos.x, AABB.xMax);
			
			AABB.yMin = std::min(pos.y, AABB.yMin);
			AABB.yMax = std::max(pos.y, AABB.yMax);
			
			AABB.zMin = std::min(pos.z, AABB.zMin);
			AABB.zMax = std::max(pos.z, AABB.zMax);
		}
	}
}