#include "stdafx.h"
#include "Audio/AudioImplementation.h"

#include "Audio/AudioManager.h"

#include <fmod_studio.hpp>

#include <vector>

namespace RocketRace
{
	AudioImplementation::AudioImplementation() {
		studioSystem = NULL;
		AudioManager::GetInstance().ErrorCheck(FMOD::Studio::System::create(&studioSystem));
		AudioManager::GetInstance().ErrorCheck(studioSystem->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, NULL));

		system = NULL;
		AudioManager::GetInstance().ErrorCheck(studioSystem->getCoreSystem(&system));
	}

	AudioImplementation::~AudioImplementation() {
		AudioManager::GetInstance().ErrorCheck(studioSystem->unloadAll());
		AudioManager::GetInstance().ErrorCheck(studioSystem->release());
	}

	void AudioImplementation::Update() {
		std::vector<ChannelMap::iterator> stoppedChannels;
		for (auto it = channels.begin(), itEnd = channels.end(); it != itEnd; ++it) {
			bool isPlaying = false;
			it->second->isPlaying(&isPlaying);
			if (!isPlaying) {
				stoppedChannels.push_back(it);
			}
		}
		for (auto& it : stoppedChannels) {
			channels.erase(it);
		}
		AudioManager::GetInstance().ErrorCheck(studioSystem->update());
	}
} // namespace RocketRace
