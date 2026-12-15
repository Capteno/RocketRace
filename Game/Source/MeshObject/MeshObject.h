#pragma once
#include "Light/LightId.h"
#include "MeshObject/Drawable.h"
#include "Resources/ILoader.h"

namespace RocketRace
{
	class MeshObject : public Drawable
	{
	public:
		MeshObject() = delete;
		MeshObject(const ILoader& loader);
		explicit MeshObject(const Mesh& sourceMesh);

		void Draw() override;
		void DrawShadowMap(LightId lightId) override;
	};
}
