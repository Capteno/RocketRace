#include "stdafx.h"
#include "MeshObject/BoundingBox.h"

#include <algorithm>
#include <limits>

using namespace DirectX;

namespace RocketRace
{
	BoundingBox TransformBox(const BoundingBox& local, DirectX::FXMMATRIX world) noexcept
	{
		constexpr float big = std::numeric_limits<float>::max();
		constexpr float low = std::numeric_limits<float>::lowest();

		BoundingBox aabbWorld = {big, low, big, low, big, low};

		float x[2] = {local.xMin, local.xMax};
		float y[2] = {local.yMin, local.yMax};
		float z[2] = {local.zMin, local.zMax};

		for (auto xx : x) {
			for (auto yy : y) {
				for (auto zz : z) {
					XMFLOAT3 p;
					XMStoreFloat3(&p, XMVector3Transform(XMVectorSet(xx, yy, zz, 1.f), world));

					aabbWorld.xMin = std::min(aabbWorld.xMin, p.x);
					aabbWorld.yMin = std::min(aabbWorld.yMin, p.y);
					aabbWorld.zMin = std::min(aabbWorld.zMin, p.z);

					aabbWorld.xMax = std::max(aabbWorld.xMax, p.x);
					aabbWorld.yMax = std::max(aabbWorld.yMax, p.y);
					aabbWorld.zMax = std::max(aabbWorld.zMax, p.z);
				}
			}
		}
		return aabbWorld;
	}
} // namespace RocketRace
