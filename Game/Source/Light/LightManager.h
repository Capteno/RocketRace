#pragma once

#include "Light/DirectionalLight.h"
#include "Light/Headlight.h"
#include "Light/LightParams.h"
#include "Light/ProjTunnel.h"
#include "Light/SpotTunnel.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Utils/Constants.h"

#include <array>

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

		std::array<Light*, lightCount> lights
		{
			&sun,
			&moon,
			&spot1,
			&spot2,
			&spot3,
			&headlightL,
			&headlightR,
			&projTunnelL,
			&projTunnelR
		};

		bool seeShadowMap = false;

	public:
		static LightManager& GetInstance() noexcept {
			static LightManager instance;
			return instance;
		}

		void Init();

		void Update();

		void SetSeeShadowMap(bool see) noexcept { seeShadowMap = see; }
		bool GetSeeShadowMap() const noexcept { return seeShadowMap; }

		void GetLightParams(LightParams* lightParams, DirectX::XMMATRIX matWorld) noexcept {
			for (size_t i = 0; i < lightCount; ++i)
			{
				lightParams[i] = lights[i]->GetLightParams(matWorld);
			}
		}

		LightParams GetLightParams(LightId lightId) noexcept {
			return lights[ToIndex(lightId)]->GetLightParams(DirectX::XMMatrixIdentity());
		}

		DirectX::XMMATRIX GetMatLightViewProj(LightId lightId) noexcept {
			return lights[ToIndex(lightId)]->GetMatViewProj();
		}

		ID3D11ShaderResourceView* GetMask(LightId lightId) noexcept {
			return lights[ToIndex(lightId)]->GetMask();
		}

		bool IsObjectInFrustrum(BoundingBox* boundingBox, LightId lightId);

		void Day() noexcept;
		void Night() noexcept;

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
