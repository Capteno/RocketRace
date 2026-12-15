#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

namespace RocketRace
{
	class SpriteVertex
	{
	public:
		SpriteVertex() = default;
		SpriteVertex(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& texCoord) noexcept
			: position(position)
			, texCoord(texCoord)
		{
		}

	public:
		static UINT numElements;
		static D3D11_INPUT_ELEMENT_DESC layout[];
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT2 texCoord;
	};
} // namespace RocketRace
