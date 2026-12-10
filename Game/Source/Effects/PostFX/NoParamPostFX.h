#pragma once
#include "Effects/PostFX/PostFX.h"

#include <string>

namespace RocketRace
{
	class NoParamPostFX : public PostFX
	{
		std::string fxName;

	public:
		NoParamPostFX(const std::string& name);
		virtual ~NoParamPostFX() = default;

		void Draw() override;
	};
}