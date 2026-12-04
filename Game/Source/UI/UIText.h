#pragma once
#include "UI/TextRenderer.h"
#include "UI/UIElement.h"

#include <functional>
#include <memory>
#include <string>

namespace RocketRace
{
	class UIText : public UIElement
	{
	private:
		std::unique_ptr<TextRenderer> textRenderer;
		DirectX::XMINT4 brushColor;
		DirectX::XMINT4 backgroundColor;
		std::wstring text;
	public:
		UIText(std::unique_ptr<TextRenderer>, DirectX::XMFLOAT2, DirectX::XMFLOAT2, DirectX::XMINT4, DirectX::XMINT4, size_t, std::function<void()>& _f);
		UIText(std::unique_ptr<TextRenderer>, DirectX::XMFLOAT2, DirectX::XMFLOAT2, DirectX::XMINT4, DirectX::XMINT4, size_t);
		void Update(const std::wstring& str) override;
		void HoverAnimation() override;
		void RemoveHoverAnimation() override;
		~UIText() {
			textRenderer.reset();
		}

		void ChangeBrushColor(const DirectX::XMINT4 color) override { textRenderer->ChangeBrush(color); }
	};
} // namespace RocketRace
