#include "stdafx.h"
#include "Light/SpotTunnel.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

#include <cmath>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void SpotTunnel::Init(float angle, int timeInit, int newDelay)
	{
		deviationAngle = angle;
		time = timeInit;
		delay = newDelay;

		lightParams.isSpot = true;
		matProj = XMMatrixPerspectiveFovLH(SPOT_FOV, 1.0f, SPOT_NEAR_PLANE, SPOT_FAR_PLANE);
		lightParams.nearPlane = SPOT_NEAR_PLANE;
		lightParams.farPlane = SPOT_FAR_PLANE;
		lightParams.attenuationRange = SPOT_ATTENUATION_RANGE;

		posLight = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
		dirLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
		upLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

		matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

		Update();

		matViewProj = matView * matProj;
		ExtractFrustumPlanes(matViewProj);
	}

	void SpotTunnel::Update()
	{
		time++;

		const bool isInTunnel = VehicleManager::GetInstance().GetVehicle()->IsInTunnel();

		if (isInTunnel && !isOn) {
			if (timeDelay == delay) {
				isOn = true;
			}
			else 
			{
				timeDelay++;
			}
		}
		else if (!isInTunnel && isOn) {
			if (timeDelay == 0) {
				isOn = false;
			}
			else
			{
				timeDelay--;
			}
		}

		if (isOn) {

			PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
			PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();
			PxVec3 forward = rot.getBasisVector2();

			XMVECTOR posNorm = XMVector3Normalize(XMVectorSet(-pos.x, pos.y, pos.z, 0.0f));

			XMMATRIX rotationMatrix = XMMatrixRotationY(deviationAngle);
			XMVECTOR deviation = 10.0f * posNorm;
			deviation = XMVector3Transform(deviation, rotationMatrix);

			posLight = XMVectorAdd(XMVectorSet(-pos.x, pos.y, pos.z, 1.0f), deviation);
			dirLight = -deviation;
			upLight = XMVectorSet(-forward.x, forward.y, forward.z, 0.0f);

			lightParams.position = posLight;
			lightParams.diffuse = GetColor();

			matView = XMMatrixLookAtLH(posLight, posLight + dirLight, upLight);

			matViewProj = matView * matProj;

			ExtractFrustumPlanes(matViewProj);
		}
		else {
			lightParams.diffuse = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}

	XMVECTOR SpotTunnel::GetColor() const noexcept
	{
		float speed = 0.01f;
		float intensity = 0.3f;

		// Fréquence de variation
		float omega = speed * 2.0f * XM_PI;

		// RGB basé sur les sinusoïdes déphasées
		float r = intensity * (sin(omega * time) + 1.0f) / 2.0f;              // Rouge
		float g = intensity * (sin(omega * time + 2.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Vert
		float b = intensity * (sin(omega * time + 4.0f * XM_PI / 3.0f) + 1.0f) / 2.0f;  // Bleu

		return XMVectorSet(r, g, b, 1.0f);
	}
} // namespace RocketRace
