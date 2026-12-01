#pragma once
#include "UI/UIElement.h"
#include "UI/AfficheurTexte.h"
class UITexte : public UIElement
{
private:
	std::unique_ptr<AfficheurTexte> afficheurTexte;
	XMINT4 brushColor;
	XMINT4 backgroundColor;
	std::wstring text;
public:
	UITexte(std::unique_ptr<AfficheurTexte>, XMFLOAT2, XMFLOAT2, XMINT4, XMINT4, size_t, std::function<void()>& _f);
	UITexte(std::unique_ptr<AfficheurTexte>, XMFLOAT2, XMFLOAT2, XMINT4, XMINT4, size_t);
	void Update(const std::wstring& str) override;
	void HoverAnimation() override;
	void RemoveHoverAnimation() override;
	~UITexte() {
		afficheurTexte.reset();
	}

	void ChangeBrushColor(const XMINT4 color) override { afficheurTexte->ChangeBrush(color); }
};

