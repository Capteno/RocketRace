#include "stdafx.h"
#include "Light/Light.h"

#include "Light/LightParams.h"

#include <vector>

using namespace DirectX;

namespace RocketRace
{
	LightParams Light::GetLightParams(XMMATRIX matWorld) noexcept {
		lightParams.matWorldViewProj = XMMatrixTranspose(matWorld * matViewProj);
		return lightParams;
	}

	void Light::ExtractFrustumPlanes(XMMATRIX viewProjMatrix) {
		planes = std::vector<XMFLOAT4>();

		// Left Frustum Plane
		// Add first column of the matrix to the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._11,
			viewProjMatrix._24 + viewProjMatrix._21,
			viewProjMatrix._34 + viewProjMatrix._31,
			viewProjMatrix._44 + viewProjMatrix._41));

		// Right Frustum Plane
		// Subtract first column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._11,
			viewProjMatrix._24 - viewProjMatrix._21,
			viewProjMatrix._34 - viewProjMatrix._31,
			viewProjMatrix._44 - viewProjMatrix._41));

		// Top Frustum Plane
		// Subtract second column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._12,
			viewProjMatrix._24 - viewProjMatrix._22,
			viewProjMatrix._34 - viewProjMatrix._32,
			viewProjMatrix._44 - viewProjMatrix._42));

		// Bottom Frustum Plane
		// Add second column of the matrix to the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._12,
			viewProjMatrix._24 + viewProjMatrix._22,
			viewProjMatrix._34 + viewProjMatrix._32,
			viewProjMatrix._44 + viewProjMatrix._42));

		// Near Frustum Plane
		// We could add the third column to the fourth column to get the near plane,
		// but we don't have to do this because the third column IS the near plane
		planes.push_back(XMFLOAT4(viewProjMatrix._13,
			viewProjMatrix._23,
			viewProjMatrix._33,
			viewProjMatrix._43));

		// Far Frustum Plane
		// Subtract third column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._13,
			viewProjMatrix._24 - viewProjMatrix._23,
			viewProjMatrix._34 - viewProjMatrix._33,
			viewProjMatrix._44 - viewProjMatrix._43));
	}
} // namespace RocketRace
