#pragma once
#include "QuadMesh.h"

namespace PM3D
{
	class Pixelisation : public QuadMesh
	{

	public:
		Pixelisation() {
			InitEffet();
		}
		virtual ~Pixelisation() = default;

		void InitEffet() override;

		void Draw() override;
	};
}