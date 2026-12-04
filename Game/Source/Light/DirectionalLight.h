#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class DirectionalLight : public Light
	{
	public:
		DirectionalLight() = default;
		~DirectionalLight() = default;

		void Init(DirectX::XMVECTOR dir, DirectX::XMVECTOR position, DirectX::XMVECTOR ambient, DirectX::XMVECTOR diffuse, DirectX::XMVECTOR specular);
		void Update(DirectX::XMVECTOR cameraPos, DirectX::XMVECTOR cameraDir);
	};
} // namespace RocketRace
