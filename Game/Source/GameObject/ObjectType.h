#pragma once

#include <PxPhysicsAPI.h>

#include <cstdint>

namespace RocketRace
{
	enum class ObjectType : uint8_t
	{
		Planet = 0,
		Vehicle = 1,

		// === Obstacles === //

		HardObject = 2,
		Relief = 3,
		HayBale = 4,
		DeadZone = 5,
		ExitWall = 6,

		// === Triggers === //

		Storm = 7,
		ChangingBiome = 8,
		EntryTunnel = 9,
		ExitTunnel = 10,
		Boost = 11,
		SuperBoost = 12,
		SuperSuperBoost = 13,
		MysterieBox = 14,
		GoalCow = 15,

		// === Animaux === //

		Cow = 16,
		Penguin = 17,
		PolarBear =18,

		// === Glace === //

		IceIn = 19,
		IceOut = 20,
	};

	constexpr uint32_t ToIndex(ObjectType objectType) { return static_cast<uint32_t>(objectType); }

	inline bool IsPair(const physx::PxFilterData& filterData0, const physx::PxFilterData& filterData1, ObjectType objectType0, ObjectType objectType1)
	{
		return	(filterData0.word0 == ToIndex(objectType0) && filterData1.word0 == ToIndex(objectType1)) ||
				(filterData1.word0 == ToIndex(objectType0) && filterData0.word0 == ToIndex(objectType1));
	}

} // namespace RocketRace
