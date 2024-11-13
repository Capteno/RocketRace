#pragma once

#include <map>
#include <string>
#include "AfficheurTexte.h"
#include "UIElement.h"
using namespace PM3D;
class UIManager
{
private:
    UIManager() = default;
    ~UIManager() = default;

    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    // Stockage des objets mesh
    std::map<std::string, UIElement*> uiObjects;

public:
    static UIManager& GetInstance() {
        static UIManager instance;
        return instance;
    }

    //std::map<std::string, AfficheurTexte*> GetUIObjects() { return uiObjects; }
    //AfficheurTexte* GetUIObject(std::string id) { if(uiObjects.find(id)!=uiObjects.end()) return uiObjects[id]; }
    void UpdateUIObject(std::string id, std::wstring text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Update(text); }
    void HideUIObject(std::string id, std::wstring text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Hide(); }
    void ShowUIObject(std::string id, std::wstring text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Show(); }
    void AddUIObject(std::string id, UIElement* _uiObject) {
        uiObjects.insert(std::pair{ id, _uiObject });
    };
    void DetectClickOnButton(long x, long y, long z) {};
};
