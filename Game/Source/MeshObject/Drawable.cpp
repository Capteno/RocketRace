#include "stdafx.h"
#include "MeshObject/Drawable.h"

#include "Core/WindowsEngine.h"
#include "Effects/ShaderManager.h"
#include "MeshObject/Vertex.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <limits>
#include <memory>

using namespace DirectX;

namespace RocketRace
{
	Drawable::Drawable() noexcept { device = WindowsEngine::GetInstance().GetDevice(); }

	void Drawable::UpdateBoundingBoxWorld() {
		aabbWorld = TransformBox(mesh->aabb, transform.World());
	}
}