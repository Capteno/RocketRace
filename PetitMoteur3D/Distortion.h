#pragma once
#include "QuadMesh.h"

namespace PM3D
{
	class Distortion : public QuadMesh
	{

	public:
		Distortion() = default;
		virtual ~Distortion() = default;

		virtual void InitEffet();

		virtual void Draw();
	};
}