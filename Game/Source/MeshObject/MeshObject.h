#pragma once
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Resources/ILoader.h"

#include <string>
#include <vector>
namespace RocketRace
{
	class MeshObject : public Object3D
	{
	public:
		MeshObject() = delete;
		MeshObject(const ILoader& loader);
		explicit MeshObject(const Mesh& sourceMesh);

		void Draw() override;
		void DrawShadowMap(LightId lightId) override;
	};
}