#pragma once
#include "ObjetMesh.h"
namespace PM3D
{
    class MiniMapMesh : public ObjetMesh
    {
    public :
        MiniMapMesh(const IChargeur& chargeur);
        void InitEffet();
        void Draw();
    };
}

