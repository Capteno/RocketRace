#include "stdafx.h"
#include "Effects/PostFX/PostFX.h"

#include "Core/WindowsEngine.h"

namespace RocketRace
{
	PostFX::PostFX() : device(WindowsEngine::GetInstance().GetDevice())
	{
	}
}