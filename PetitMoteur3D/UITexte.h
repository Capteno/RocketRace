#pragma once
#include "UIElement.h"
#include "AfficheurTexte.h"
class UITexte : public UIElement
{
private:
	std::unique_ptr<AfficheurTexte> afficheurTexte;
	XMINT4 brushColor;
	XMINT4 backgroundColor;
	std::wstring text;
public:
	UITexte(std::unique_ptr<AfficheurTexte>, XMFLOAT2, XMFLOAT2, XMINT4, XMINT4, int, std::function<void()>& _f);
	void Update(const std::wstring& str) override;
	~UITexte() {
		afficheurTexte.reset();
	}
};

