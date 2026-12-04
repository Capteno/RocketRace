#include "stdafx.h"
#include "UI/UITexte.h"

#include "UI/AfficheurTexte.h"
#include "UI/functions.h"

#include <cstdlib>
#include <functional>
#include <memory>
#include <string>

using namespace DirectX;

namespace PM3D
{
	UITexte::UITexte(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, size_t k, std::function<void()>& _f)
		: afficheurTexte(std::move(_afficheurTexte)), brushColor(_brushColor), backgroundColor(_backgroundColor){
		positionRatio = _position;
		sizeRatio = _size;
		isDisplayed = true;
		key = k;
		f = _f;
		isButton = true;
	}
	UITexte::UITexte(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, size_t k)
		: afficheurTexte(std::move(_afficheurTexte)), brushColor(_brushColor), backgroundColor(_backgroundColor) {
		positionRatio = _position;
		sizeRatio = _size;
		isDisplayed = true;
		key = k;
		f = f_void;
		isButton = false;
	}
	void UITexte::Update(const std::wstring& str) {
		text = str;
		afficheurTexte->Ecrire(str);
	}

	void UITexte::HoverAnimation() {
		isHovered = true;
		XMINT4 newBG = XMINT4(backgroundColor.x, std::abs(backgroundColor.y - (backgroundColor.y - 128)/3),
			std::abs(backgroundColor.z - (backgroundColor.z - 128) / 3), 
			std::abs(backgroundColor.w - (backgroundColor.w - 128) / 3));
		afficheurTexte->ChangeBackground(newBG);
		afficheurTexte->Ecrire(text);
	}
	void UITexte::RemoveHoverAnimation() {
		isHovered = false;
		afficheurTexte->ChangeBackground(backgroundColor);
		afficheurTexte->Ecrire(text);
	}
} // namespace PM3D
