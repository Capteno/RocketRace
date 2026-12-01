#pragma once
#include "MeshObject/ObjetMesh.h"
namespace PM3D
{
    class MiniMapMesh : public ObjetMesh
    {
    public :
        MiniMapMesh(const IChargeur& chargeur);
		~MiniMapMesh() = default;

        void InitEffet();
        void Draw();
    };
}

