#pragma once
#include "Effects/PostFX/PostFX.h"

#include <string>

namespace RocketRace
{
	class NoParamPostFX : public PostFX
	{
		std::string fxName;

	public:
		NoParamPostFX(const std::string& _fxName) : fxName(_fxName) {
			InitEffect();
		}
		virtual ~NoParamPostFX() = default;

		void InitEffect() override;

		void Draw() override;
	};
}