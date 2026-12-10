#pragma once

namespace RocketRace
{
	struct ParticleType
	{
		float positionX, positionY, positionZ;
		float red, green, blue;
		float velocity;
		bool isActive;
		int frameCount;
	};
} // namespace RocketRace
