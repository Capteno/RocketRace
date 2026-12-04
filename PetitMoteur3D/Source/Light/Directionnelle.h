#pragma once
#include "Light/Light.h"

namespace PM3D
{
	class Directionnelle : public Light
	{
	public:
		Directionnelle() = default;
		~Directionnelle() = default;

		void Init(DirectX::XMVECTOR dir, DirectX::XMVECTOR position, DirectX::XMVECTOR ambient, DirectX::XMVECTOR diffuse, DirectX::XMVECTOR specular);
		void Update(DirectX::XMVECTOR cameraPos, DirectX::XMVECTOR cameraDir);
	};
} // namespace PM3D
