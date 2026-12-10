#pragma once

#include <DirectXMath.h>

namespace RocketRace
{
	struct BoundingBox {
		float xMin, xMax, yMin, yMax, zMin, zMax;
	};

	BoundingBox TransformBox(const BoundingBox& local, DirectX::FXMMATRIX world) noexcept;
} // namespace RocketRace
