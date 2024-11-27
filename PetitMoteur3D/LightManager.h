#pragma once

#include "VehicleManager.h"
#include "CameraManager.h"
#include "TypeLight.h"
#include "Constantes.h"
#include "Util.h"
#include "PxPhysicsAPI.h"
#include "Light.h"


class LightManager
{
private:
	LightManager() = default;
	~LightManager() = default;

	LightManager(const LightManager&) = delete;
	LightManager& operator=(const LightManager&) = delete;

	STypeLight::Enum currentLight = STypeLight::SUN;

	Light sun = Light();
	Light moon = Light();

	bool seeShadowMap = false;

public:
	static LightManager& GetInstance() {
		static LightManager instance;
		return instance;
	}

	void Init() {
		sun.Init(XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f));
		moon.Init(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
	}

	void Update() {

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
	}

	void SwitchLight() {
		if (currentLight == STypeLight::SUN) {
			currentLight = STypeLight::MOON;
		}
		else {
			currentLight = STypeLight::SUN;
		}
	}

	void SetSeeShadowMap(bool see) { seeShadowMap = see; }
	bool GetSeeShadowMap() { return seeShadowMap; }

	XMMATRIX GetMatLightViewProj() { return GetMatLightViewProj(currentLight); }

	XMMATRIX GetMatLightViewProj(STypeLight::Enum lType) { return lType == STypeLight::SUN ? sun.GetMatViewProj() : moon.GetMatViewProj(); }

	STypeLight::Enum GetCurrentLight() { return currentLight; }

	bool IsObjectInFrustrum(BoundingBox* boundingBox) {
		std::vector<XMFLOAT4> Planes = (currentLight == STypeLight::SUN) ? sun.GetPlanes() : moon.GetPlanes();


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
};
