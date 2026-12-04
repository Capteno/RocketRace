#pragma once

#include <fmod_studio.hpp>

#include <iostream>
#include <map>
#include <math.h>
#include <string>

namespace PM3D
{
    struct Vector3 {
        float x;
        float y;
        float z;
    };

    struct Implementation {
        Implementation();
        ~Implementation();

        void Update();

        FMOD::Studio::System* mpStudioSystem;
        FMOD::System* mpSystem;

        int mnNextChannelId = 0;

        typedef std::map<std::string, FMOD::Sound*> SoundMap;
        typedef std::map<int, FMOD::Channel*> ChannelMap;
        typedef std::map<std::string, FMOD::Studio::EventInstance*> EventMap;
        typedef std::map<std::string, FMOD::Studio::Bank*> BankMap;

        BankMap mBanks;
        EventMap mEvents;
        SoundMap mSounds;
        ChannelMap mChannels;
    };
} // namespace PM3D
