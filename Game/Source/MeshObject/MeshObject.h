#pragma once
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Resources/Loader.h"

#include <string>
#include <vector>
namespace RocketRace
{
	class MeshObject : public Object3D
	{
	public:
		MeshObject() = default;
		MeshObject(const ILoader& loader);

		void Draw() override;
		void DrawShadowMap(LightId lightId) override;
	};
}