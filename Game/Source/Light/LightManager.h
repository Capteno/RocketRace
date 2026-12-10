#pragma once

#include "Light/DirectionalLight.h"
#include "Light/Headlight.h"
#include "Light/LightParams.h"
#include "Light/TunnelFloodlight.h"
#include "Light/SpotTunnel.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Utils/Constants.h"
#include "Utils/Singleton.h"

#include <array>

namespace RocketRace
{
	class LightManager : public Singleton<LightManager>
	{
	private:
		DirectionalLight sun = DirectionalLight();
		DirectionalLight moon = DirectionalLight();

		SpotTunnel spot1 = SpotTunnel();
		SpotTunnel spot2 = SpotTunnel();
		SpotTunnel spot3 = SpotTunnel();

		Headlight headlightL = Headlight();
		Headlight headlightR = Headlight();

		TunnelFloodlight tunnelFloodlightL = TunnelFloodlight();
		TunnelFloodlight tunnelFloodlightR = TunnelFloodlight();

		std::array<Light*, lightCount> lights
		{
			&sun,
			&moon,
			&spot1,
			&spot2,
			&spot3,
			&headlightL,
			&headlightR,
			&tunnelFloodlightL,
			&tunnelFloodlightR
		};

		bool isShadowMapVisible = false;

	public:
		void Init();

		void Update();

		void SetShadowMapVisible(bool value) noexcept { isShadowMapVisible = value; }
		bool IsShadowMapVisible() const noexcept { return isShadowMapVisible; }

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

		bool IsObjectInFrustum(const BoundingBox& boundingBox, LightId lightId) const noexcept;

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
