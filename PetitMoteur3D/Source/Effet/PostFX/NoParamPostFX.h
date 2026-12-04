#pragma once
#include "Effet/PostFX/PostFX.h"

#include <string>

namespace PM3D
{
	class NoParamPostFX : public PostFX
	{
		std::string fxName;

	public:
		NoParamPostFX(const std::string& _fxName) : fxName(_fxName) {
			InitEffet();
		}
		virtual ~NoParamPostFX() = default;

		void InitEffet() override;

		void Draw() override;
	};
}