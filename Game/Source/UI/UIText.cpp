#include "stdafx.h"
#include "UI/UIText.h"

#include "UI/functions.h"
#include "UI/TextRenderer.h"

#include <cstdlib>
#include <functional>
#include <memory>
#include <string>

using namespace DirectX;

namespace RocketRace
{
	UIText::UIText(std::unique_ptr<TextRenderer> _textRenderer, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, size_t k, std::function<void()>& _f)
		: textRenderer(std::move(_textRenderer)), brushColor(_brushColor), backgroundColor(_backgroundColor){
		positionRatio = _position;
		sizeRatio = _size;
		isDisplayed = true;
		key = k;
		f = _f;
		isButton = true;
	}
	UIText::UIText(std::unique_ptr<TextRenderer> _textRenderer, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, size_t k)
		: textRenderer(std::move(_textRenderer)), brushColor(_brushColor), backgroundColor(_backgroundColor) {
		positionRatio = _position;
		sizeRatio = _size;
		isDisplayed = true;
		key = k;
		f = f_void;
		isButton = false;
	}
	void UIText::Update(const std::wstring& str) {
		text = str;
		textRenderer->Write(str);
	}

	void UIText::HoverAnimation() {
		isHovered = true;
		XMINT4 newBG = XMINT4(backgroundColor.x, std::abs(backgroundColor.y - (backgroundColor.y - 128)/3),
			std::abs(backgroundColor.z - (backgroundColor.z - 128) / 3), 
			std::abs(backgroundColor.w - (backgroundColor.w - 128) / 3));
		textRenderer->ChangeBackground(newBG);
		textRenderer->Write(text);
	}
	void UIText::RemoveHoverAnimation() {
		isHovered = false;
		textRenderer->ChangeBackground(backgroundColor);
		textRenderer->Write(text);
	}
} // namespace RocketRace
