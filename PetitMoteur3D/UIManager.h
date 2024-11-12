#pragma once

#include <map>
#include <string>
#include "AfficheurTexte.h"
using namespace PM3D;
class UIManager
{
private:
    UIManager() = default;
    ~UIManager() = default;

    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    // Stockage des objets mesh
    std::map<std::string, AfficheurTexte*> uiObjects;

public:
    static UIManager& GetInstance() {
        static UIManager instance;
        return instance;
    }

    std::map<std::string, AfficheurTexte*> GetUIObjects() { return uiObjects; }
    AfficheurTexte* GetUIObject(std::string id) { if(uiObjects.find(id)!=uiObjects.end()) return uiObjects[id]; }
    void AddUIObject(std::string id, AfficheurTexte* _uiObject) {
        uiObjects.insert(std::pair{ id, _uiObject });
    };
};
