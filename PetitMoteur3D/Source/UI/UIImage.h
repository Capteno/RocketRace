#pragma once
#include "UI/UIElement.h"

#include <functional>

namespace PM3D
{
	class UIImage : public UIElement
	{
	public :
		UIImage(DirectX::XMFLOAT2 _position, DirectX::XMFLOAT2 _size, size_t k, std::function<void()>& _f) {positionRatio = _position; sizeRatio = _size; key = k; f = _f;}
	};
} // namespace PM3D
