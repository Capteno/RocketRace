#pragma once
#include "UI/UIElement.h"

#include <functional>

namespace RocketRace
{
	class UIImage : public UIElement
	{
	public :
		UIImage(DirectX::XMFLOAT2 _position, DirectX::XMFLOAT2 _size, size_t k, const std::function<void()>& _f)
		{
			positionRatio = _position;
			sizeRatio = _size;
			key = k;
			f = _f;
		}
	};
} // namespace RocketRace
