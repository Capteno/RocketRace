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

	Light sun = Light();
	Light moon = Light();

	Light spot = Light();

	bool seeShadowMap = false;

public:
	static LightManager& GetInstance() {
		static LightManager instance;
		return instance;
	}

	void Init() {
		sun.Init(XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f), INIT_POS_SUNLIGHT, INIT_SUN_AMBIENT, INIT_SUN_DIFFUSE, INIT_SUN_SPECULAR);
		moon.Init(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), INIT_POS_MOONLIGHT, INIT_MOON_AMBIENT, INIT_MOON_DIFFUSE, INIT_MOON_SPECULAR);
		spot.InitSpot();
	}

	void Update();

	void SetSeeShadowMap(bool see) { seeShadowMap = see; }
	bool GetSeeShadowMap() { return seeShadowMap; }

	void GetLightParams(LightParams* lightParams, XMMATRIX matWorld) {
		lightParams[0] = sun.GetLightParams(matWorld);
		lightParams[1] = moon.GetLightParams(matWorld);
		lightParams[2] = spot.GetLightParams(matWorld);
	}

	LightParams GetLightParams(STypeLight::Enum lType) {
		XMMATRIX matWorld = XMMatrixIdentity();
		switch (lType)
		{
		case STypeLight::SUN:
			return sun.GetLightParams(matWorld);
		case STypeLight::MOON:
			return moon.GetLightParams(matWorld);
		case STypeLight::SPOT:
			return spot.GetLightParams(matWorld);
		default:
			return LightParams();
		}
	}

	XMMATRIX GetMatLightViewProj(STypeLight::Enum lType) { 
		switch (lType)
		{
		case STypeLight::SUN:
			return sun.GetMatViewProj();
		case STypeLight::MOON:
			return moon.GetMatViewProj();
		case STypeLight::SPOT:
			return spot.GetMatViewProj();
		default:
			return XMMatrixIdentity();
		}
	}

	bool IsObjectInFrustrum(BoundingBox* boundingBox, STypeLight::Enum typeLight);
};
