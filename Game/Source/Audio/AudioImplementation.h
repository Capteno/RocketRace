#pragma once

#include <fmod_studio.hpp>

#include <iostream>
#include <map>
#include <math.h>
#include <string>

namespace RocketRace
{
	struct Vector3 {
		float x;
		float y;
		float z;
	};

	struct AudioImplementation {
		AudioImplementation();
		~AudioImplementation();

		void Update();

		FMOD::Studio::System* studioSystem;
		FMOD::System* system;

		int nextChannelId = 0;

		typedef std::map<std::string, FMOD::Sound*> SoundMap;
		typedef std::map<int, FMOD::Channel*> ChannelMap;
		typedef std::map<std::string, FMOD::Studio::EventInstance*> EventMap;
		typedef std::map<std::string, FMOD::Studio::Bank*> BankMap;

		BankMap banks;
		EventMap events;
		SoundMap sounds;
		ChannelMap channels;
	};
} // namespace RocketRace
