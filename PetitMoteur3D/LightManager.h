#pragma once

#include "VehicleManager.h"
#include "CameraManager.h"
#include "TypeLight.h"
#include "Constantes.h"
#include "Util.h"
#include "PxPhysicsAPI.h"
#include "Directionnelle.h"
#include "SpotTunnel.h"
#include "Headlight.h"


class LightManager
{
private:
	LightManager() = default;
	~LightManager() = default;

	LightManager(const LightManager&) = delete;
	LightManager& operator=(const LightManager&) = delete;

	Directionnelle sun = Directionnelle();
	Directionnelle moon = Directionnelle();

	SpotTunnel spot1 = SpotTunnel();
	SpotTunnel spot2 = SpotTunnel();
	SpotTunnel spot3 = SpotTunnel();

	Headlight headlightG = Headlight();
	Headlight headlightD = Headlight();

	bool seeShadowMap = false;

public:
	static LightManager& GetInstance() {
		static LightManager instance;
		return instance;
	}

	void Init() {
		sun.Init(XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f), INIT_POS_SUNLIGHT, INIT_SUN_AMBIENT, INIT_SUN_DIFFUSE, INIT_SUN_SPECULAR);
		moon.Init(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), INIT_POS_MOONLIGHT, INIT_MOON_AMBIENT, INIT_MOON_DIFFUSE, INIT_MOON_SPECULAR);

		spot1.Init(SpotTunnel::Tunnel::FRQC, 0.4f, 0);
		spot2.Init(SpotTunnel::Tunnel::FRQC, 0.0f, 10);
		spot3.Init(SpotTunnel::Tunnel::FRQC, -0.4f, 20);

		headlightG.Init(Headlight::Cote::GAUCHE);
		headlightD.Init(Headlight::Cote::DROITE);
	}

	void Update();

	void SetSeeShadowMap(bool see) { seeShadowMap = see; }
	bool GetSeeShadowMap() { return seeShadowMap; }

	void GetLightParams(LightParams* lightParams, XMMATRIX matWorld) {
		lightParams[0] = sun.GetLightParams(matWorld);
		lightParams[1] = moon.GetLightParams(matWorld);

		lightParams[2] = spot1.GetLightParams(matWorld);
		lightParams[3] = spot2.GetLightParams(matWorld);
		lightParams[4] = spot3.GetLightParams(matWorld);

		lightParams[5] = headlightG.GetLightParams(matWorld);
		lightParams[6] = headlightD.GetLightParams(matWorld);
	}

	LightParams GetLightParams(STypeLight::Enum lType) {
		XMMATRIX matWorld = XMMatrixIdentity();
		switch (lType)
		{
		case STypeLight::SUN:
			return sun.GetLightParams(matWorld);
		case STypeLight::MOON:
			return moon.GetLightParams(matWorld);
		case STypeLight::SPOT1:
			return spot1.GetLightParams(matWorld);
		case STypeLight::SPOT2:
			return spot2.GetLightParams(matWorld);
		case STypeLight::SPOT3:
			return spot3.GetLightParams(matWorld);
		case STypeLight::HEADLIGHT_G:
			return headlightG.GetLightParams(matWorld);
		case STypeLight::HEADLIGHT_D:
			return headlightD.GetLightParams(matWorld);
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
		case STypeLight::SPOT1:
			return spot1.GetMatViewProj();
		case STypeLight::SPOT2:
			return spot2.GetMatViewProj();
		case STypeLight::SPOT3:
			return spot3.GetMatViewProj();
		case STypeLight::HEADLIGHT_G:
			return headlightG.GetMatViewProj();
		case STypeLight::HEADLIGHT_D:
			return headlightD.GetMatViewProj();
		default:
			return XMMatrixIdentity();
		}
	}

	bool IsObjectInFrustrum(BoundingBox* boundingBox, STypeLight::Enum typeLight);
};
