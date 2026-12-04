#pragma once

#include <functional>
#include <string>

namespace RocketRace
{
	class UIElement
	{
	protected:
		DirectX::XMFLOAT2 positionRatio{};
		DirectX::XMFLOAT2 sizeRatio{};
		size_t key = 0;
		bool isHovered = false;
		bool isButton = false;
	public:
		std::function<void()> f;
		bool isDisplayed = false;
		UIElement() = default;
		virtual ~UIElement() = default;
		// Pas de noexcept sur ces implémentations vides : UITexte les redéfinit avec des appels qui peuvent lever
		virtual void Update(const std::wstring& /*str*/) {}
		virtual void ChangeBrushColor(const DirectX::XMINT4 /*color*/) {}
		virtual void HoverAnimation() {}
		virtual void RemoveHoverAnimation() {}
		bool IsPressed(float x, float y) const noexcept;
		bool IsHovered() const noexcept { return isHovered; }
		bool IsButton() const noexcept { return isButton; }
		size_t GetKey() const noexcept { return key; }

	};
} // namespace RocketRace
