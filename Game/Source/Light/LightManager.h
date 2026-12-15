#pragma once

#include "Light/DirectionalLight.h"
#include "Light/Headlight.h"
#include "Light/LightId.h"
#include "Light/LightParams.h"
#include "Light/SpotTunnel.h"
#include "Light/TunnelFloodlight.h"
#include "MeshObject/Drawable.h"
#include "Utils/Constants.h"
#include "Utils/Singleton.h"

#include <array>

namespace RocketRace
{
	class LightManager : public Singleton<LightManager>
	{
	private:
		// Lumières
		DirectionalLight sun = DirectionalLight();
		DirectionalLight moon = DirectionalLight();

		SpotTunnel spot1 = SpotTunnel();
		SpotTunnel spot2 = SpotTunnel();
		SpotTunnel spot3 = SpotTunnel();

		Headlight headlightL = Headlight();
		Headlight headlightR = Headlight();

		TunnelFloodlight tunnelFloodlightL = TunnelFloodlight();
		TunnelFloodlight tunnelFloodlightR = TunnelFloodlight();

		// Indexé par LightId : même ordre que l'énumération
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

		void TurnOffSpots() noexcept
		{
			spot1.SetTimeDelay(0);
			spot2.SetTimeDelay(0);
			spot3.SetTimeDelay(0);
		}

	public:
		// ===== Cycle de vie =====
		void Init();
		void Update();

		void Restart()
		{
			Day();
			TurnOffSpots();

			Update();
		}

		// ===== Jour et nuit =====
		void Day() noexcept;
		void Night() noexcept;

		// ===== Ombres =====
		void SetShadowMapVisible(bool value) noexcept { isShadowMapVisible = value; }
		bool IsShadowMapVisible() const noexcept { return isShadowMapVisible; }

		bool IsObjectInFrustum(const BoundingBox& boundingBox, LightId lightId) const noexcept;

		// ===== Paramètres des lumières =====
		void GetLightParams(LightParams* lightParams, DirectX::XMMATRIX matWorld) noexcept
		{
			for (size_t i = 0; i < lightCount; ++i)
			{
				lightParams[i] = lights[i]->GetLightParams(matWorld);
			}
		}

		LightParams GetLightParams(LightId lightId) noexcept { return lights[ToIndex(lightId)]->GetLightParams(DirectX::XMMatrixIdentity()); }
		DirectX::XMMATRIX GetMatLightViewProj(LightId lightId) noexcept { return lights[ToIndex(lightId)]->GetMatViewProj(); }
		ID3D11ShaderResourceView* GetMask(LightId lightId) noexcept { return lights[ToIndex(lightId)]->GetMask(); }
	};
} // namespace RocketRace