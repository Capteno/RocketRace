#include "stdafx.h"
#include "UIManager.h"
#include "MoteurWindows.h"

void UIManager::AddUIObject(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::function<void()>& _f) {

    auto pTexte = std::make_unique<AfficheurTexte>(MoteurWindows::GetInstance().GetDispositif(), size.x, size.y,
        font.get(), _brushColor, _backgroundColor);
    mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);
    uiObjects.insert(std::pair{ id, new UIElement(std::move(pTexte), 
        XMFLOAT2(static_cast<float>(position.x)/width, static_cast<float>(position.y)/height), 
        XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), _brushColor, _backgroundColor, _f) });
}