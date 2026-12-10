#pragma once
#include "MeshObject/MeshObject.h"
#include "Resources/ILoader.h"
namespace RocketRace
{
	class MiniMapMesh : public MeshObject
	{
	private:
		struct MiniMapParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMMATRIX	matWorldViewProj{};	// la matrice totale=
			DirectX::XMVECTOR	vAMat{};			// la valeur ambiante du matériau
			float				hasTexture = 0.0f;		// Texture ou materiau
			DirectX::XMFLOAT3	padding{};			// Ne sert à rien, garanti le multiple de 16
		};

		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;

	public :
		MiniMapMesh(const ILoader& loader);
		~MiniMapMesh() = default;

		void InitEffect();
		void Draw() override;
	};
}

