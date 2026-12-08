#include "stdafx.h"
#include "MeshObject/Object3D.h"

#include "Core/WindowsEngine.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <limits>
#include <memory>

using namespace DirectX;

namespace RocketRace
{
	Object3D::Object3D() noexcept { pDevice = WindowsEngine::GetInstance().GetDevice(); }

	void Object3D::UpdateBoundingBoxWorld() {
		AABBWorld = TransformBox(mesh->AABB, transform.World());
	}
}