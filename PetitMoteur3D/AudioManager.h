#pragma once

#include "fmod_studio.hpp"
#include "fmod.hpp"
#include <string>
#include <map>
#include <vector>
#include <math.h>
#include <iostream>
#include "AudioImplementation.h"

using namespace std;

class AudioManager {
private:
    
	bool isMuted = false;
    bool isRadioOn = false;
    int  currentRadio = 1;
    int currentVolume = 3;

	AudioManager() = default;
	~AudioManager() = default;

	AudioManager(const AudioManager&) = delete;
	AudioManager& operator=(const AudioManager&) = delete;

public:
	static AudioManager& GetInstance() {
		static AudioManager instance;
		return instance;
	}

	bool GetMute() { return isMuted; }
    void SetMute(bool mute) { isMuted = mute; if (!isMuted) { SetVolumeAllEvents(currentVolume); } }

    Implementation* sgpImplementation = nullptr;

    void Init();
    void LoadBanks();
    void LoadBank(const string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
    void LoadEvents();    void LoadEvent(const string& strEventName);
    void LoadSound(const string& strSoundName, bool b3d = true, bool bLooping = false, bool bStream = false);
    void UnLoadSound(const string& strSoundName);

    void SetChannel3dPosition(int nChannelId, const Vector3& vPosition);
    void SetChannelVolume(int nChannelId, float fVolumedB);
    void SetVolumeEvent(const std::string& strEventName, float fVolumedB);
    void SetVolumeAllEvents(float fVolumedB);
    void SetEventParameter(const string& strEventName, const string& strParameterName, float fValue);

    FMOD_STUDIO_PLAYBACK_STATE GetEventPlaybackState(const string& strEventName) const;
    void GetEventParameter(const string& strEventName, const string& strEventParameter, float* parameter);

    void PlayEvent(const string& strEventName);
    void PlayLoadedEvent(const string& strEventName);
    int  PlaySound(const string& strSoundName, const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);

    void StopEvent(const string& strEventName, bool bImmediate = false);
    void StopAllChannels();

    void Update();
    void UpdateEngineSound();
    void UpdateThunderSound(float percent);
    void UpdateAmbientSound(float percent);
    void UpdateHeartSound(float percent);
    void UpdateRadio();

    void OnTitleScreen();
    void OnPlay();
    void OnRetry();
    void OnMute();
    void OnEntryBiomeWarm();
    void OnEntryBiomeCold();
    void OnVehicleEntryTunnel();
    void OnVehicleExitTunnel();

    FMOD_VECTOR VectorToFmod(const Vector3& vPosition);
    float dbToVolume(float db);
    float VolumeTodB(float volume);
    bool IsEventPlaying(const string& strEventName) const;
    int ErrorCheck(FMOD_RESULT result);
    float PercentagetodB(float percentage) {
        //return pow(10, percentage) * 60/ pow(10, 5) - 60;
        //return -50 + 10 * percentage;
        return -40 + log10f(percentage+1)*40/ log10f(6);
    }

    void RaiseVolume() { if (currentVolume >= 5) return;
        currentVolume++;
        SetVolumeEvent("event:/Vehicles/Car Engine", PercentagetodB(max(0,currentVolume-1)));
        SetVolumeEvent("event:/ContactSounds/Statics/Hay", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Cow", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Penguin", PercentagetodB(currentVolume));
        //SetVolumeEvent("event:/ContactSounds/Animaux/PolarBear", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/GOAL", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Boost", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Bad", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight good", PercentagetodB(currentVolume));
        Update();
        //if (!isMuted) { SetVolumeAllEvents(PercentagetodB(currentVolume)); sgpImplementation->Update(); }
    }
    void DecreaseVolume() { if (currentVolume <= 0) return; 
        currentVolume--;
        SetVolumeEvent("event:/Vehicles/Car Engine", PercentagetodB(max(0, currentVolume - 1)));
        SetVolumeEvent("event:/ContactSounds/Statics/Hay", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Cow", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Penguin", PercentagetodB(currentVolume));
        //SetVolumeEvent("event:/ContactSounds/Animaux/PolarBear", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/GOAL", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Boost", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Bad", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Good", PercentagetodB(currentVolume));
        Update();
        //if (!isMuted) { SetVolumeAllEvents(PercentagetodB(currentVolume)); sgpImplementation->Update();} 
    }
    void Cleanup();

    //void Set3dListenerAndOrientation(const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);
    // void StopChannel(int nChannelId);
    // bool IsPlaying(int nChannelId) const;
};