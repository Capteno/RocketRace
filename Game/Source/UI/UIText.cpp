#include "stdafx.h"
#include "UI/UIText.h"

#include "UI/TextRenderer.h"

#include <cstdlib>
#include <functional>
#include <memory>
#include <string>

using namespace DirectX;

namespace RocketRace
{
	UIText::UIText(std::unique_ptr<TextRenderer> newTextRenderer, XMFLOAT2 position, XMFLOAT2 size, XMINT4 newBrushColor, XMINT4 newBackgroundColor, size_t k, const std::function<void()>& action)
		: textRenderer(std::move(newTextRenderer)), brushColor(newBrushColor), backgroundColor(newBackgroundColor){
		positionRatio = position;
		sizeRatio = size;
		isDisplayed = true;
		key = k;
		onClick = action;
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
