#pragma once
#include "QuadMesh.h"

namespace PM3D
{
	class Pixelisation : public QuadMesh
	{

	public:
		Pixelisation() = default;
		virtual ~Pixelisation() = default;

		virtual void InitEffet();

		virtual void Draw();
	};
}