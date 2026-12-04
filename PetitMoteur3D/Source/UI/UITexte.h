#pragma once
#include "UI/AfficheurTexte.h"
#include "UI/UIElement.h"

#include <functional>
#include <memory>
#include <string>

namespace PM3D
{
	class UITexte : public UIElement
	{
	private:
		std::unique_ptr<AfficheurTexte> afficheurTexte;
		DirectX::XMINT4 brushColor;
		DirectX::XMINT4 backgroundColor;
		std::wstring text;
	public:
		UITexte(std::unique_ptr<AfficheurTexte>, DirectX::XMFLOAT2, DirectX::XMFLOAT2, DirectX::XMINT4, DirectX::XMINT4, size_t, std::function<void()>& _f);
		UITexte(std::unique_ptr<AfficheurTexte>, DirectX::XMFLOAT2, DirectX::XMFLOAT2, DirectX::XMINT4, DirectX::XMINT4, size_t);
		void Update(const std::wstring& str) override;
		void HoverAnimation() override;
		void RemoveHoverAnimation() override;
		~UITexte() {
			afficheurTexte.reset();
		}

		void ChangeBrushColor(const DirectX::XMINT4 color) override { afficheurTexte->ChangeBrush(color); }
	};
} // namespace PM3D
