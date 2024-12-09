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

	void SetMute(bool mute) { isMuted = mute; }

    Implementation* sgpImplementation = nullptr;

    void Init();
    void LoadBanks();
    void LoadEvents();
    void SetVolumeEvents();

    void Update();
    void UpdateEngineSound();
    void UpdateThunderSound(float percent);
    void UpdateAmbientSound(float percent);
    void UpdateHeartSound(float percent);

    void Cleanup();
    int ErrorCheck(FMOD_RESULT result);

    void LoadBank(const string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
    void LoadEvent(const string& strEventName);
    void LoadSound(const string& strSoundName, bool b3d = true, bool bLooping = false, bool bStream = false);
    void UnLoadSound(const string& strSoundName);
    void Set3dListenerAndOrientation(const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);
    int  PlaySound(const string& strSoundName, const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);
    void PlayEvent(const string& strEventName);
    void StopChannel(int nChannelId);
    void StopEvent(const string& strEventName, bool bImmediate = false);
    void GetEventParameter(const string& strEventName, const string& strEventParameter, float* parameter);
    void SetEventParameter(const string& strEventName, const string& strParameterName, float fValue);
    void StopAllChannels();
    void SetChannel3dPosition(int nChannelId, const Vector3& vPosition);
    void SetChannelVolume(int nChannelId, float fVolumedB);
	void SetVolumeAllEvents(float fVolumedB);
    void SetVolumeEvent(const std::string& strEventName, float fVolumedB);
    bool IsPlaying(int nChannelId) const;
    bool IsEventPlaying(const string& strEventName) const;

	FMOD_STUDIO_PLAYBACK_STATE GetEventPlaybackState(const string& strEventName) const;


    float dbToVolume(float db);
    float VolumeTodB(float volume);
    FMOD_VECTOR VectorToFmod(const Vector3& vPosition);

	void OnTitleScreen();
    void OnPlay();
    void OnRetry();
	void OnMute();
    void PlayLoadedEvent(const string& strEventName);

    void EntryBiomeWarm();
    void EntryBiomeCold();

    void VehicleEntryTunnel();
    void VehicleExitTunnel();
};