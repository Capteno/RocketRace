#include "stdafx.h"
#include "MeshObject/MeshObject.h"

#include "Core/WindowsEngine.h"
#include "Light/LightManager.h"
#include "Light/LightId.h"
#include "MeshObject/Vertex.h"
#include "Resources/ILoader.h"
#include "resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <string>
#include <vector>

using namespace DirectX;

namespace RocketRace
{
	MeshObject::MeshObject(const ILoader& loader) : MeshObject(MeshManager::GetInstance().Get(loader)) {}

	MeshObject::MeshObject(const Mesh& sourceMesh)
	{
		mesh = &sourceMesh;
		UpdateBoundingBoxWorld();
	}

	void MeshObject::Draw()
	{
		if (!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) // si l'objet est dans le frustum, on le dessine 
		{
			return;
		}

		MeshRenderer::GetInstance().Draw(*mesh, transform.World());
	}

	void MeshObject::DrawShadowMap(LightId lightId)
	{
		if (!LightManager::GetInstance().IsObjectInFrustum(GetBoundingBox(), lightId) ||
			!CameraManager::GetInstance().IsObjectInFrustum(GetBoundingBox())) {
			return;
		}

		MeshRenderer::GetInstance().DrawShadow(*mesh, transform.World(), lightId);
	}
}