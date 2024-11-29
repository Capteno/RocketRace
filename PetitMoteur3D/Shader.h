#pragma once
#include "stdafx.h" 

#include "d3dx11effect.h"
#include "util.h"
#include "Constantes.h"
#include "resource.h"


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

	ID3DX11Effect* GetEffet() const { return pEffet; }
	ID3DX11EffectTechnique* GetTechnique() const { return pTechnique; }
	ID3DX11EffectPass* GetPasse() const { return pPasse; }
};
