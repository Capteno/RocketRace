#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <string>

namespace RocketRace
{
	class Material
	{
	public:
		std::string textureFileName;
		std::string materialName;

		ID3D11ShaderResourceView* textureD3D;

		DirectX::XMFLOAT4 ambient;
		DirectX::XMFLOAT4 diffuse;
		DirectX::XMFLOAT4 specular;
		float power;
		bool isTransparent;
		Material() noexcept
		{
			ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
			diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
			specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
			isTransparent = false;
			power = 4;
			textureD3D = nullptr;
		}
	};
} // namespace RocketRace
