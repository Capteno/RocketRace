#include "stdafx.h"
#include "Light/LightManager.h"

#include "Camera/CameraManager.h"
#include "Light/LightId.h"
#include "MeshObject/Drawable.h"

using namespace DirectX;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void LightManager::Init()
	{
		sun.Init(DirectX::XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f), INIT_POS_SUNLIGHT, SUN_AMBIENT, SUN_DIFFUSE, SUN_SPECULAR);
		moon.Init(DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), INIT_POS_MOONLIGHT, MOON_AMBIENT, MOON_DIFFUSE, MOON_SPECULAR);

		spot1.Init(0.4f, 0, 0);
		spot2.Init(0.0f, 10, 30);
		spot3.Init(-0.4f, 20, 15);

		headlightL.Init(Headlight::Side::Left);
		headlightR.Init(Headlight::Side::Right);

		tunnelFloodlightL.Init(DirectX::XM_PI / 2.0);
		tunnelFloodlightR.Init(-DirectX::XM_PI / 2.0);
	}

	void LightManager::Update()
	{
		XMVECTOR cameraPos;
		XMVECTOR cameraDir;

		if (isShadowMapVisible)
		{
			cameraPos = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetPosition();
			cameraDir = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetDirection();
		}
		else
		{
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
		tunnelFloodlightL.Update();
		tunnelFloodlightR.Update();
	}

	// ==================================================================================================================================================== //
	// =================================================================== JOUR ET NUIT =================================================================== //
	// ==================================================================================================================================================== //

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

	// ==================================================================================================================================================== //
	// ====================================================================== OMBRES ====================================================================== //
	// ==================================================================================================================================================== //

	bool LightManager::IsObjectInFrustum(const BoundingBox& boundingBox, LightId lightId) const noexcept
	{
		return lights[ToIndex(lightId)]->GetFrustum().Intersects(boundingBox);
	}
} // namespace RocketRace