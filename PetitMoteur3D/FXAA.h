#pragma once
#include "PostFX.h"

namespace PM3D
{
	class FXAA : public PostFX
	{
		ID3D11Texture2D* pPostFXTexture1 = nullptr;
		ID3D11ShaderResourceView* pPostFXSRV1 = nullptr;
		ID3D11RenderTargetView* pPostFXRTV1 = nullptr;

		ID3DX11EffectPass* LumaPass = nullptr;
		ID3DX11EffectPass* blurPass = nullptr;


	public:
		FXAA() {
			InitEffet();
		}
		virtual ~FXAA() {
			DXRelacher(pPostFXTexture1);
			DXRelacher(pPostFXRTV1);
			DXRelacher(pPostFXSRV1);
		}

		void InitEffet() override;
		void UpdateSize();

		void Draw() override;
	};
}