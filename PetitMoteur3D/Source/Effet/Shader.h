#pragma once
#include "stdafx.h" 

#include "d3dx11effect.h"
#include "Utils/util.h"
#include "Utils/Constantes.h"
#include "Ressource/resource.h"


#include <string>

class Shader
{
private:
	std::string name;

	ID3DX11Effect* pEffet = nullptr;
	ID3DX11EffectTechnique* pTechnique = nullptr;
	ID3DX11EffectPass* pPasse = nullptr;

public:

	Shader(const std::string& name);

	~Shader()
	{
		DXRelacher(pEffet);
	}

	ID3DX11Effect* GetEffet() const noexcept { return pEffet; }
	ID3DX11EffectTechnique* GetTechnique() const noexcept { return pTechnique; }
	ID3DX11EffectPass* GetPasse() const noexcept { return pPasse; }
};
