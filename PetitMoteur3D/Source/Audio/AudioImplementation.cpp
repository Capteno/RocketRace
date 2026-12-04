#include "stdafx.h"
#include "Audio/AudioImplementation.h"

#include "Audio/AudioManager.h"

#include <fmod_studio.hpp>

#include <vector>

namespace PM3D
{
    Implementation::Implementation() {
        mpStudioSystem = NULL;
        AudioManager::GetInstance().ErrorCheck(FMOD::Studio::System::create(&mpStudioSystem));
        AudioManager::GetInstance().ErrorCheck(mpStudioSystem->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, NULL));

        mpSystem = NULL;
    	AudioManager::GetInstance().ErrorCheck(mpStudioSystem->getCoreSystem(&mpSystem));
    }

    Implementation::~Implementation() {
        AudioManager::GetInstance().ErrorCheck(mpStudioSystem->unloadAll());
        AudioManager::GetInstance().ErrorCheck(mpStudioSystem->release());
    }

    void Implementation::Update() {
        std::vector<ChannelMap::iterator> pStoppedChannels;
        for (auto it = mChannels.begin(), itEnd = mChannels.end(); it != itEnd; ++it) {
            bool bIsPlaying = false;
            it->second->isPlaying(&bIsPlaying);
            if (!bIsPlaying) {
                pStoppedChannels.push_back(it);
            }
        }
        for (auto& it : pStoppedChannels) {
            mChannels.erase(it);
        }
        AudioManager::GetInstance().ErrorCheck(mpStudioSystem->update());
    }
} // namespace PM3D
