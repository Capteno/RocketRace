#pragma once 
#include "stdafx.h" 
#include "dispositif.h" 

using namespace DirectX;
namespace PM3D
{
	// Classe : CObjet3D 
	// 
	// BUT : Classe de base de tous nos objets 3D 
	// 
	class CObjet3D
	{
	public:
		virtual ~CObjet3D() = default;
		virtual void Anime(float tempsEcoule) {};
		virtual void Move(float x, float y, float z) {};
		virtual void Draw() {};
	};
} // namespace PM3D