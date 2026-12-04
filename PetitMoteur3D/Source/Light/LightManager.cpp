#include "stdafx.h"
#include "Light/LightManager.h"

#include "Camera/CameraManager.h"
#include "Light/TypeLight.h"
#include "MeshObject/Objet3D.h"

#include <vector>

using namespace DirectX;

namespace PM3D
{
	void LightManager::Update() {

		XMVECTOR cameraPos;
		XMVECTOR cameraDir;

		if (seeShadowMap) {
			cameraPos = CameraManager::GetInstance().GetCurrentVehiculeCamera()->GetPosition();
			cameraDir = CameraManager::GetInstance().GetCurrentVehiculeCamera()->GetDirection();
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
		headlightG.Update();
		headlightD.Update();
		projTunnelG.Update();
		projTunnelD.Update();
	}

	bool LightManager::IsObjectInFrustrum(BoundingBox* boundingBox, STypeLight::Enum typeLight) {
		std::vector<XMFLOAT4> Planes;
		switch (typeLight)
		{
		case STypeLight::SUN:
			Planes = sun.GetPlanes();
			break;
		case STypeLight::MOON:
			Planes = moon.GetPlanes();
			break;
		case STypeLight::SPOT1:
			Planes = spot1.GetPlanes();
			break;
		case STypeLight::SPOT2:
			Planes = spot2.GetPlanes();
			break;
		case STypeLight::SPOT3:
			Planes = spot3.GetPlanes();
			break;
		case STypeLight::HEADLIGHT_G:
			Planes = headlightG.GetPlanes();
			break;
		case STypeLight::HEADLIGHT_D:
			Planes = headlightD.GetPlanes();
			break;
		case STypeLight::PROJ_G:
			Planes = projTunnelG.GetPlanes();
			break;
		case STypeLight::PROJ_D:
			Planes = projTunnelD.GetPlanes();
			break;
		default:
			break;
		}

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
} // namespace PM3D
