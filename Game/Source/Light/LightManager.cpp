#include "stdafx.h"
#include "Light/LightManager.h"

#include "Camera/CameraManager.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"

#include <vector>

using namespace DirectX;

namespace RocketRace
{
	void LightManager::Init()
	{
		sun.Init(DirectX::XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f), INIT_POS_SUNLIGHT, SUN_AMBIENT, SUN_DIFFUSE, SUN_SPECULAR);
		moon.Init(DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), INIT_POS_MOONLIGHT, MOON_AMBIENT, MOON_DIFFUSE, MOON_SPECULAR);

		spot1.Init(0.4f, 0, 0);
		spot2.Init(0.0f, 10, 30);
		spot3.Init(-0.4f, 20, 15);

		headlightL.Init(Headlight::LEFT_SIDE);
		headlightR.Init(Headlight::RIGHT_SIDE);

		projTunnelL.Init(DirectX::XM_PI / 2.0);
		projTunnelR.Init(-DirectX::XM_PI / 2.0);
	}

	void LightManager::Update() {

		XMVECTOR cameraPos;
		XMVECTOR cameraDir;

		if (seeShadowMap) {
			cameraPos = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetPosition();
			cameraDir = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetDirection();
		}
		else {
			cameraPos = CameraManager::GetInstance().GetCurrentCamera()->GetPosition();
			cameraDir = CameraManager::GetInstance().GetCurrentCamera()->GetDirection();
		}

		sun.Update(cameraPos, cameraDir);
		moon.Update(cameraPos, cameraDir);
		spot1.Update();
		spot2.Update();
		spot3.Update();
		headlightL.Update();
		headlightR.Update();
		projTunnelL.Update();
		projTunnelR.Update();
	}

	bool LightManager::IsObjectInFrustrum(BoundingBox* boundingBox, LightId lightId) {
		std::vector<XMFLOAT4> Planes = lights[ToIndex(lightId)]->GetPlanes();

		if (boundingBox == nullptr) {
			return true;
		}
		for (int i = 0; i < 6; i++)
		{
			// Check each plane of the frustum
			const XMFLOAT4& plane = Planes[i];

			// Find the positive and negative vertex
			XMFLOAT3 positive, negative;
			positive.x = (plane.x >= 0) ? boundingBox->xMax : boundingBox->xMin;
			positive.y = (plane.y >= 0) ? boundingBox->yMax : boundingBox->yMin;
			positive.z = (plane.z >= 0) ? boundingBox->zMax : boundingBox->zMin;

			negative.x = (plane.x >= 0) ? boundingBox->xMin : boundingBox->xMax;
			negative.y = (plane.y >= 0) ? boundingBox->yMin : boundingBox->yMax;
			negative.z = (plane.z >= 0) ? boundingBox->zMin : boundingBox->zMax;

			// If the positive vertex is outside the plane, the box is outside the frustum
			float distPositive = plane.x * positive.x + plane.y * positive.y + plane.z * positive.z + plane.w;
			if (distPositive < 0)
				return false;
		}
		return true;
	}

	void LightManager::Day() noexcept
	{
		sun.SetAmbient(SUN_AMBIENT);
		sun.SetDiffuse(SUN_DIFFUSE);
		sun.SetSpecular(SUN_SPECULAR);

		moon.SetAmbient(MOON_AMBIENT);
		moon.SetDiffuse(MOON_DIFFUSE);
		moon.SetSpecular(MOON_SPECULAR);
	}

	void LightManager::Night() noexcept
	{
		const DirectX::XMVECTOR zero{};
		sun.SetAmbient(zero);
		sun.SetDiffuse(zero);
		sun.SetSpecular(zero);

		moon.SetAmbient(zero);
		moon.SetDiffuse(zero);
		moon.SetSpecular(zero);
	}
} // namespace RocketRace
