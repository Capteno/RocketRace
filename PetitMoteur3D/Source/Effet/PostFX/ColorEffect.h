#pragma once
#include "Effet/PostFX/PostFX.h"

namespace PM3D
{
	class ColorEffect : public PostFX
	{
	private:
		int time = 0;

		XMVECTOR GetColor() const noexcept;
		void UpdateSize();

		ID3D11Texture2D* pPostFXTexture1 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV1 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV1 = nullptr;

		ID3D11Texture2D* pPostFXTexture2 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV2 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV2 = nullptr;

		ID3D11Texture2D* pPostFXTexture3 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV3 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV3 = nullptr;

		ID3DX11EffectPass* colorPass = nullptr;
		ID3DX11EffectPass* blurHPass = nullptr;
		ID3DX11EffectPass* blurVPass = nullptr;
		ID3DX11EffectPass* combinePass = nullptr;

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			XMVECTOR	color;		// Couleur à comparer.
		};

	public:
		ColorEffect() {
			InitEffet();
		}

		virtual ~ColorEffect() {
			DXRelacher(pPostFXTexture1);
			DXRelacher(pPostFXRTV1);
			DXRelacher(pPostFXSRV1);

			DXRelacher(pPostFXTexture2);
			DXRelacher(pPostFXRTV2);
			DXRelacher(pPostFXSRV2);

			DXRelacher(pPostFXTexture3);
			DXRelacher(pPostFXRTV3);
			DXRelacher(pPostFXSRV3);
		}

		void InitEffet() override;

		void Draw() override;

		
	};
}