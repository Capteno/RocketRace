#pragma once

#include "VehicleManager.h"
#include "TypeLight.h"
#include "Constantes.h"

class LightManager
{
private:
	LightManager() = default;
	~LightManager() = default;

	LightManager(const LightManager&) = delete;
	LightManager& operator=(const LightManager&) = delete;

	std::vector<XMFLOAT4> SunPlanes;
	std::vector<XMFLOAT4> MoonPlanes;

	XMMATRIX matSunViewProj;
	XMMATRIX matMoonViewProj;

	STypeLight::Enum currentLight = STypeLight::SUN;

public:
	static LightManager& GetInstance() {
		static LightManager instance;
		return instance;
	}

	void Init() {
		Update();
	}

	void Update() {
		PxRigidBody* vehicule = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic();

		float xPovVeh = -vehicule->getGlobalPose().p.x;
		float zPovVeh = vehicule->getGlobalPose().p.z;
		UpdateMoon(xPovVeh, zPovVeh);
		UpdateSun(xPovVeh, zPovVeh);
		
	}

	void UpdateSun(float xPovVeh, float zPovVeh) {
		
		XMVECTOR posLight = XMVectorSet(xPovVeh, 750.0f, zPovVeh, 1.0f);
		XMVECTOR dirLight = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
		XMVECTOR upLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

		XMMATRIX matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);
		float halfHeight = 75;
		float halfWidth = 75;
		XMMATRIX matProj = XMMatrixOrthographicOffCenterLH(-halfWidth, halfWidth, -halfHeight, halfHeight, PLAN_RAPPROCHE, 750.0f);

		matSunViewProj = matView * matProj;

		ExtractFrustumPlanes(matSunViewProj, STypeLight::SUN);
	}

	void UpdateMoon(float xPovVeh, float zPovVeh) {

		XMVECTOR posLight = XMVectorSet(xPovVeh, -750.0f, zPovVeh, 1.0f);
		XMVECTOR dirLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
		XMVECTOR upLight = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);

		XMMATRIX matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);
		float halfHeight = 75;
		float halfWidth = 75;
		XMMATRIX matProj = XMMatrixOrthographicOffCenterLH(-halfWidth, halfWidth, -halfHeight, halfHeight, PLAN_RAPPROCHE, 750.0f);

		matMoonViewProj = matView * matProj;

		ExtractFrustumPlanes(matMoonViewProj, STypeLight::MOON);
	}

	void SwitchLight() {
		if (currentLight == STypeLight::SUN) {
			currentLight = STypeLight::MOON;
		}
		else {
			currentLight = STypeLight::SUN;
		}
	}

	XMMATRIX GetMatLightViewProj() { return currentLight == STypeLight::SUN ? matSunViewProj : matMoonViewProj; }

	XMMATRIX GetMatLightViewProj(STypeLight::Enum lType) { return lType == STypeLight::SUN ? matSunViewProj : matMoonViewProj; }

	STypeLight::Enum GetCurrentLight() { return currentLight; }

	bool IsObjectInFrustrum(BoundingBox* boundingBox) {
		if (boundingBox == nullptr) {
			return true;
		}
		for (int i = 0; i < 6; i++)
		{
			// Check each plane of the frustum
			const XMFLOAT4& plane = (currentLight == STypeLight::SUN) ? SunPlanes[i] : MoonPlanes[i];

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

	void ExtractFrustumPlanes(XMMATRIX viewProjMatrix, STypeLight::Enum lType) {
		std::vector<XMFLOAT4> planes = std::vector<XMFLOAT4>();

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

		if (lType == STypeLight::SUN) {
			SunPlanes = planes;
		}
		else {
			MoonPlanes = planes;
		}
	}

};
