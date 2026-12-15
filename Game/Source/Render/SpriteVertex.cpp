#include "stdafx.h"
#include "Render/SpriteVertex.h"

namespace RocketRace
{
	// Definir l’organisation de notre sommet
	D3D11_INPUT_ELEMENT_DESC SpriteVertex::layout[] =
	{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D11_INPUT_PER_VERTEX_DATA, 0},
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12,
	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
	UINT SpriteVertex::numElements = ARRAYSIZE(layout);
} // namespace RocketRace
