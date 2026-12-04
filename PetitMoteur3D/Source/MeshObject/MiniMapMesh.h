#pragma once
#include "MeshObject/ObjetMesh.h"
#include "Ressource/Chargeur.h"
namespace PM3D
{
    class MiniMapMesh : public ObjetMesh
    {
    public :
        MiniMapMesh(const IChargeur& chargeur);
		~MiniMapMesh() = default;

        void InitEffet();
        void Draw() override;
    };
}

