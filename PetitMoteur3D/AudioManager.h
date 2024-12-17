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
    
	bool isMuted        = false;
    bool isRadioOn      = false;
    bool needUpdate     = true;
    bool isGameScreen   = false; // Besoin de ça car MoteurWindows.h dans le AudioManager.cpp -> conflit ambigu "byte" 
    int  currentRadio   = 1;
    int  currentVolume  = 3;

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
    int  GetCurrentVolume() { return currentVolume; }
    void SetMute(bool mute) { isMuted = mute; if (!isMuted) { SetVolumeAllEvents(currentVolume); } }
    void SetIsGameScreen(bool _bool) { isGameScreen = _bool; }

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

    void StopAllEvents();
    void StopEvent(const string& strEventName, bool bImmediate = false);
    void StopAllChannels();

    void Update();
    void UpdateEngineSound();
    void UpdateThunderSound(float percent);
    void UpdateAmbientSound(float percent);
    void UpdateHeartSound(float percent);
    void UpdateRadio();
    void UpdateDB();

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

    float PercentagetodB(float percentage);
    void RaiseVolume();
    void DecreaseVolume();

    void Cleanup();

    //void Set3dListenerAndOrientation(const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);
    // void StopChannel(int nChannelId);
    // bool IsPlaying(int nChannelId) const;
};