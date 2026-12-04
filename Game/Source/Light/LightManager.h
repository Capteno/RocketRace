#pragma once

#include "Light/DirectionalLight.h"
#include "Light/Headlight.h"
#include "Light/LightParams.h"
#include "Light/ProjTunnel.h"
#include "Light/SpotTunnel.h"
#include "Light/TypeLight.h"
#include "MeshObject/Object3D.h"
#include "Utils/Constants.h"

namespace RocketRace
{
	class LightManager
	{
	private:
		LightManager() = default;
		~LightManager() = default;

		LightManager(const LightManager&) = delete;
		LightManager& operator=(const LightManager&) = delete;

		DirectionalLight sun = DirectionalLight();
		DirectionalLight moon = DirectionalLight();

		SpotTunnel spot1 = SpotTunnel();
		SpotTunnel spot2 = SpotTunnel();
		SpotTunnel spot3 = SpotTunnel();

		Headlight headlightL = Headlight();
		Headlight headlightR = Headlight();

		ProjTunnel projTunnelL = ProjTunnel();
		ProjTunnel projTunnelR = ProjTunnel();

		bool seeShadowMap = false;

	public:
		static LightManager& GetInstance() noexcept {
			static LightManager instance;
			return instance;
		}

		void Init() {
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

		void Update();

		void SetSeeShadowMap(bool see) noexcept { seeShadowMap = see; }
		bool GetSeeShadowMap() const noexcept { return seeShadowMap; }

		void GetLightParams(LightParams* lightParams, DirectX::XMMATRIX matWorld) noexcept {
			lightParams[0] = sun.GetLightParams(matWorld);
			lightParams[1] = moon.GetLightParams(matWorld);

			lightParams[2] = spot1.GetLightParams(matWorld);
			lightParams[3] = spot2.GetLightParams(matWorld);
			lightParams[4] = spot3.GetLightParams(matWorld);

			lightParams[5] = headlightL.GetLightParams(matWorld);
			lightParams[6] = headlightR.GetLightParams(matWorld);

			lightParams[7] = projTunnelL.GetLightParams(matWorld);
			lightParams[8] = projTunnelR.GetLightParams(matWorld);
		}

		LightParams GetLightParams(STypeLight::Enum lType) noexcept {
			const DirectX::XMMATRIX matWorld = DirectX::XMMatrixIdentity();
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
			case STypeLight::HEADLIGHT_L:
				return headlightL.GetLightParams(matWorld);
			case STypeLight::HEADLIGHT_R:
				return headlightR.GetLightParams(matWorld);
			case STypeLight::PROJ_L:
				return projTunnelL.GetLightParams(matWorld);
			case STypeLight::PROJ_R:
				return projTunnelR.GetLightParams(matWorld);
			default:
				return LightParams();
			}
		}

		DirectX::XMMATRIX GetMatLightViewProj(STypeLight::Enum lType) noexcept {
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
			case STypeLight::HEADLIGHT_L:
				return headlightL.GetMatViewProj();
			case STypeLight::HEADLIGHT_R:
				return headlightR.GetMatViewProj();
			case STypeLight::PROJ_L:
				return projTunnelL.GetMatViewProj();
			case STypeLight::PROJ_R:
				return projTunnelR.GetMatViewProj();
			default:
				return DirectX::XMMatrixIdentity();
			}
		}

		ID3D11ShaderResourceView* GetMask(STypeLight::Enum lType) noexcept {
			switch (lType)
			{
			case STypeLight::SUN:
				return sun.GetMask();
			case STypeLight::MOON:
				return moon.GetMask();
			case STypeLight::SPOT1:
				return spot1.GetMask();
			case STypeLight::SPOT2:
				return spot2.GetMask();
			case STypeLight::SPOT3:
				return spot3.GetMask();
			case STypeLight::HEADLIGHT_L:
				return headlightL.GetMask();
			case STypeLight::HEADLIGHT_R:
				return headlightR.GetMask();
			case STypeLight::PROJ_L:
				return projTunnelL.GetMask();
			case STypeLight::PROJ_R:
				return projTunnelR.GetMask();
			default:
				return nullptr;
			}
		}

		bool IsObjectInFrustrum(BoundingBox* boundingBox, STypeLight::Enum typeLight);

		void Day() noexcept {
			sun.SetAmbient(SUN_AMBIENT);
			sun.SetDiffuse(SUN_DIFFUSE);
			sun.SetSpecular(SUN_SPECULAR);

			moon.SetAmbient(MOON_AMBIENT);
			moon.SetDiffuse(MOON_DIFFUSE);
			moon.SetSpecular(MOON_SPECULAR);
		}

		void Night() noexcept {
			const DirectX::XMVECTOR zero{};
			sun.SetAmbient(zero);
			sun.SetDiffuse(zero);
			sun.SetSpecular(zero);

			moon.SetAmbient(zero);
			moon.SetDiffuse(zero);
			moon.SetSpecular(zero);
		}

		void TurnOffSpots() noexcept {
			spot1.SetTimeDelay(0);
			spot2.SetTimeDelay(0);
			spot3.SetTimeDelay(0);
		}

		void Restart() {
			Day();
			TurnOffSpots();

			Update();
		}
	};
} // namespace RocketRace
