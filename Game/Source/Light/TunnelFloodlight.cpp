#include "stdafx.h"
#include "Light/TunnelFloodlight.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/Conversions.h"

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void TunnelFloodlight::Init(float angle)
	{
		deviationAngle = angle;

		lightParams.isProj = true;
		matProj = XMMatrixPerspectiveFovLH(PROJ_FOV, 2.0f, PROJ_NEAR_PLANE, PROJ_FAR_PLANE);

		posLight = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
		dirLight = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
		upLight = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

		UpdateView();
		Update();
	}

	void TunnelFloodlight::Update()
	{
		const bool isInTunnel = VehicleManager::GetInstance().GetVehicle()->IsInTunnel();

		if (isInTunnel) {
			mask = UIManager::GetInstance().GetTextureTimeHalfTurn();

			PxVec3 pos = VehicleManager::GetInstance().GetVehicle()->GetPosition();
			PxQuat rot = VehicleManager::GetInstance().GetVehicle()->GetRotation();

			pos.x = 0.0;
			pos = pos.getNormalized() * (RADIUS_PLANET + 5.0f);

			XMVECTOR posNorm = XMVector3Normalize(ToDirectX(pos));

			XMMATRIX rotationMatrix = XMMatrixRotationY(deviationAngle);
			XMVECTOR deviation = 10.0f * posNorm;
			deviation = XMVector3Transform(deviation, rotationMatrix);

			// Tangente unitaire au tunnel (grand cercle x = 0) à la position du véhicule ; son signe n'importe pas, (f.t)t est inchangé
			const XMVECTOR tunnel = XMVector3Normalize(XMVector3Cross(XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), posNorm));
			XMVECTOR forward = ToDirectX(rot.getBasisVector2());
			XMVECTOR deviationTunnel = XMVector3Dot(forward, tunnel) * tunnel;

			posLight = ToDirectX(pos);
			posLight = posLight + 15 * deviationTunnel;
			dirLight = -deviation;
			upLight = posNorm;

			lightParams.position = posLight;
			lightParams.diffuse = XMVECTOR{ 1.0f, 1.0f, 1.0f, 0.0f };

			UpdateView();
		}
		else {
			lightParams.diffuse = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
} // namespace RocketRace
