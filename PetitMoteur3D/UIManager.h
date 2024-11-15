#pragma once

#include <map>
#include <string>
#include "AfficheurSprite.h"
#include "AfficheurTexte.h"
#include "UIElement.h"
#include "GameObject/DirectXMeshObject.h"
#include "RenderManager.h"
using namespace PM3D;
class UIManager : public DirectXMeshObject
{
private:
    UIManager() = default;
    ~UIManager() = default;

    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    // Stockage des objets mesh
    std::map<std::string, UIElement*> uiObjects;
    //std::unique_ptr<AfficheurSprite> mesh;
    std::unique_ptr<Gdiplus::Font> font;
    int width;
    int height;

public:
    static UIManager& GetInstance() {
        static UIManager instance;
        return instance;
    }
    void SetMesh(std::unique_ptr<AfficheurSprite> _mesh){
        mesh = std::move(_mesh);
        RenderManager::GetInstance().AddMeshAlwaysRendered(this);
    }
    void SetFont(std::unique_ptr<Gdiplus::Font> _font) {
        font = std::move(_font);
    }
    void UpdateSize(int w, int h) {
        width = w;
        height = h;
    }
    //std::map<std::string, AfficheurTexte*> GetUIObjects() { return uiObjects; }
    //AfficheurTexte* GetUIObject(std::string id) { if(uiObjects.find(id)!=uiObjects.end()) return uiObjects[id]; }
    void UpdateUIObject(std::string id, std::wstring& text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Update(text); }
    void HideUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Hide(); }
    void ShowUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Show(); }
    void AddUIObject(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::function<void()>& _f);
    void DetectClickOnButton(long x, long y, long z) {
        for (auto& pair : uiObjects) {
            if (pair.second->IsPressed(static_cast<float>(x)/width, static_cast<float>(y)/height))
                pair.second->f();
        }
    };
};
