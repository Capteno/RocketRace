#pragma once
#include "UI/UIElement.h"

#include <functional>

namespace RocketRace
{
	class UIImage : public UIElement
	{
	public :
		UIImage(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, size_t k, const std::function<void()>& action)
		{
			positionRatio = position;
			sizeRatio = size;
			key = k;
			onClick = action;
		}
	};
} // namespace RocketRace
