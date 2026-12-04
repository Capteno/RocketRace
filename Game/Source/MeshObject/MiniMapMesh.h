#pragma once
#include "MeshObject/MeshObject.h"
#include "Resources/Loader.h"
namespace RocketRace
{
	class MiniMapMesh : public MeshObject
	{
	public :
		MiniMapMesh(const ILoader& loader);
		~MiniMapMesh() = default;

		void InitEffect();
		void Draw() override;
	};
}

