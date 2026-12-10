#include "stdafx.h"
#include "Audio/AudioManager.h"

#include "Audio/AudioImplementation.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Input/InputManager.h"
#include "Space/SpaceManager.h"
#include "Utils/util.h"

#include <fmod_studio.hpp>

#include <cmath>
#include <iostream>
#include <memory>

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::Init() {
		implementation = std::make_unique<AudioImplementation>();

		LoadBanks();
		LoadEvents();
		OnTitleScreen();
		SetVolumeAllEvents(PercentageToDb(currentVolume));
	}

	// ==================================================================================================================================================== //
	// ==================================================================== CHARGEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::LoadBanks() {
		LoadBank(DataPath("Audio/Banks/Desktop/Vehicles.bank"),          FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/FrequenceSounds.bank"),   FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/OST.bank"),               FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/ContactSounds.bank"),     FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/DistanceSounds.bank"),    FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/Radio.bank"),             FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/Menu.bank"),              FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/Event.bank"),             FMOD_STUDIO_LOAD_BANK_NORMAL);

		LoadBank(DataPath("Audio/Banks/Desktop/Master.bank"),            FMOD_STUDIO_LOAD_BANK_NORMAL);
		LoadBank(DataPath("Audio/Banks/Desktop/Master.strings.bank"),    FMOD_STUDIO_LOAD_BANK_NORMAL);
	}

	void AudioManager::LoadBank(const std::string& bankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags) {
		auto it = implementation->banks.find(bankName);
		if (it != implementation->banks.end())
			return;
		FMOD::Studio::Bank* bank;
		AudioManager::ErrorCheck(implementation->studioSystem->loadBankFile(bankName.c_str(), flags, &bank));
		if (bank) {
			implementation->banks[bankName] = bank;
		}
	}

	void AudioManager::LoadEvents() {
		LoadEvent("event:/Vehicles/Car Engine");

		LoadEvent("event:/OST/OST Biome Chaud");
		LoadEvent("event:/OST/OST Biome Froid");
		LoadEvent("event:/OST/Defeat");
		LoadEvent("event:/OST/NewRecord");

		LoadEvent("event:/FrequenceSounds/Birds");
		LoadEvent("event:/FrequenceSounds/OhOhOh");

		LoadEvent("event:/Radio/Changement");
		LoadEvent("event:/Radio/Radio1");
		LoadEvent("event:/Radio/Radio2");
		LoadEvent("event:/Radio/Radio3");

		LoadEvent("event:/ContactSounds/Statics/Hay");
		LoadEvent("event:/ContactSounds/Statics/HardObject");

		LoadEvent("event:/ContactSounds/Animaux/Cow");
		LoadEvent("event:/ContactSounds/Animaux/Penguin");
		LoadEvent("event:/ContactSounds/Animaux/Bear");

		LoadEvent("event:/ContactSounds/GOAL");
		LoadEvent("event:/ContactSounds/Boost");
		LoadEvent("event:/ContactSounds/Malus");

		LoadEvent("event:/ContactSounds/Spotlight/Spotlight");
		LoadEvent("event:/ContactSounds/Spotlight/Spotlight Bad");
		LoadEvent("event:/ContactSounds/Spotlight/Spotlight Good");

		LoadEvent("event:/DistanceSounds/Storm");
		LoadEvent("event:/DistanceSounds/Heart");
		LoadEvent("event:/DistanceSounds/Thunder");

		LoadEvent("event:/Event/EruptionVolcan");
		LoadEvent("event:/Event/321");
		LoadEvent("event:/Event/Klaxon");
		LoadEvent("event:/Event/Go");
		LoadEvent("event:/Event/DecaleGo");

		LoadEvent("event:/Menu/Volume");
		LoadEvent("event:/Menu/Hover");
	}

	void AudioManager::LoadEvent(const std::string& eventName) {
		auto it = implementation->events.find(eventName);
		if (it != implementation->events.end())
			return;
		FMOD::Studio::EventDescription* eventDescription = NULL;
		FMOD_RESULT result = implementation->studioSystem->getEvent(eventName.c_str(), &eventDescription);
		AudioManager::ErrorCheck(result, eventName);
		if (eventDescription) {
			FMOD::Studio::EventInstance* eventInstance = NULL;
			AudioManager::ErrorCheck(eventDescription->createInstance(&eventInstance), eventName);
			if (eventInstance) {
				implementation->events[eventName] = eventInstance;
			}
		}
	}

	void AudioManager::LoadSound(const std::string& soundName, bool is3d, bool isLooping, bool isStream) {
		auto it = implementation->sounds.find(soundName);
		if (it != implementation->sounds.end())
			return;

		FMOD_MODE mode = FMOD_DEFAULT;
		mode |= is3d ? FMOD_3D : FMOD_2D;
		mode |= isLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
		mode |= isStream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

		FMOD::Sound* sound = nullptr;
		AudioManager::ErrorCheck(implementation->system->createSound(soundName.c_str(), mode, nullptr, &sound), soundName);
		if (sound) {
			implementation->sounds[soundName] = sound;
		}

	}

	void AudioManager::UnloadSound(const std::string& soundName) {
		auto it = implementation->sounds.find(soundName);
		if (it == implementation->sounds.end())
			return;

		AudioManager::ErrorCheck(it->second->release(), soundName);
		implementation->sounds.erase(it);
	}

	// ==================================================================================================================================================== //
	// ====================================================================== SETTERS ===================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::SetChannel3dPosition(int channelId, const Vector3& sourcePosition) {
		auto it = implementation->channels.find(channelId);
		if (it == implementation->channels.end())
			return;

		FMOD_VECTOR position = VectorToFmod(sourcePosition);
		AudioManager::ErrorCheck(it->second->set3DAttributes(&position, NULL));
	}

	void AudioManager::SetChannelVolume(int channelId, float volumeDb) {
		auto it = implementation->channels.find(channelId);
		if (it == implementation->channels.end())
			return;

		AudioManager::ErrorCheck(it->second->setVolume(DbToVolume(volumeDb)));
	}

	void AudioManager::SetVolumeEvent(const std::string& eventName, float volumeDb) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end()) { return; }

		AudioManager::ErrorCheck(it->second->setVolume(DbToVolume(volumeDb)));
	}

	void AudioManager::SetVolumeAllEvents(float volumeDb) {
		for (auto& it : implementation->events)
		{
			float v;
			it.second->getVolume(&v);
			if (VolumeToDb(v) > -80)
				AudioManager::ErrorCheck(it.second->setVolume(DbToVolume(volumeDb)));
		}
	}

	void AudioManager::SetEventParameter(const std::string& eventName, const std::string& parameterName, float value) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end()) {
			return;
		}

		if (AudioManager::ErrorCheck(it->second->setParameterByName(parameterName.c_str(), value)) != FMOD_OK) {
			return;
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== GETTERS ===================================================================== //
	// ==================================================================================================================================================== //

	FMOD_STUDIO_PLAYBACK_STATE AudioManager::GetEventPlaybackState(const std::string& eventName) const {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end())
			return FMOD_STUDIO_PLAYBACK_STATE::FMOD_STUDIO_PLAYBACK_STOPPED;

		FMOD_STUDIO_PLAYBACK_STATE state = FMOD_STUDIO_PLAYBACK_STOPPED;
		it->second->getPlaybackState(&state);

		return state;
	}

	void AudioManager::GetEventParameter(const std::string& eventName, const std::string& parameterName, float* parameter) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end()) {
			return;
		}

		if (AudioManager::ErrorCheck(it->second->getParameterByName(parameterName.c_str(), parameter)) != FMOD_OK) {
			return;
		}
	}

	// ==================================================================================================================================================== //
	// ======================================================================== PLAY ====================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::PlayEvent(const std::string& eventName) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end()) {
			LoadEvent(eventName);
			it = implementation->events.find(eventName);
			if (it == implementation->events.end())
				return;
		}
		it->second->start();
	}

	void AudioManager::PlayLoadedEvent(const std::string& eventName) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end()) { return; }
		it->second->start();
	}

	int AudioManager::PlaySound(const std::string& soundName, const Vector3& sourcePosition, float volumeDb) {
		int channelId = implementation->nextChannelId++;
		auto it = implementation->sounds.find(soundName);
		if (it == implementation->sounds.end())
		{
			LoadSound(soundName);
			it = implementation->sounds.find(soundName);
			if (it == implementation->sounds.end())
			{
				return channelId;
			}
		}
		FMOD::Channel* channel = nullptr;
		AudioManager::ErrorCheck(implementation->system->playSound(it->second, nullptr, true, &channel), soundName);
		if (channel)
		{
			FMOD_MODE currMode;
			it->second->getMode(&currMode);
			if (currMode & FMOD_3D) {
				FMOD_VECTOR position = VectorToFmod(sourcePosition);
				AudioManager::ErrorCheck(channel->set3DAttributes(&position, nullptr), soundName);
			}
			AudioManager::ErrorCheck(channel->setVolume(DbToVolume(volumeDb)), soundName);
			AudioManager::ErrorCheck(channel->setPaused(false), soundName);
			implementation->channels[channelId] = channel;
		}
		return channelId;
	}

	// ==================================================================================================================================================== //
	// ======================================================================== STOP ====================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::StopAllEvents() {
		for (auto& it : implementation->events) {
			ErrorCheck(it.second->stop(FMOD_STUDIO_STOP_ALLOWFADEOUT));
			it.second->setVolume(0.0f);
		}
	}

	void AudioManager::StopEvent(const std::string& eventName, bool isImmediate) {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end())
			return;

		FMOD_STUDIO_STOP_MODE mode;
		mode = isImmediate ? FMOD_STUDIO_STOP_IMMEDIATE : FMOD_STUDIO_STOP_ALLOWFADEOUT;
		ErrorCheck(it->second->stop(mode), eventName);
	}

	void AudioManager::StopAllChannels() {
		for (auto& it : implementation->channels) {
			it.second->stop();
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::Update() {
		if (!isMuted) {
			float percent = 1 - SpaceManager::GetInstance().GetPercent();

			UpdateEngineSound();

			UpdateThunderSound(percent);
			UpdateAmbientSound(percent);
			UpdateHeartSound(percent);

			UpdateRadio();

			UpdateDB();

			implementation->Update();
		}
	}

	void AudioManager::UpdateEngineSound() {
		const float rpmRaw = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed;

		float rpm;

		if (rpmRaw < 300) {
			rpm = 1000.0f;
		}
		else if (rpmRaw > 420) {
			rpm = 5000.0f;
		}
		else {
			rpm = (rpmRaw - 300.0f) / (420.0f - 300.0f) * 5000;
		}

		SetEventParameter("event:/Vehicles/Car Engine", "RPM", rpm);
	}

	void AudioManager::UpdateThunderSound(float percent) {
		if (percent > 0.5 || !isGameScreen) {
			SetVolumeEvent("event:/DistanceSounds/Thunder", -80.0f);
		}
		else {
			const float dB = PercentageToDb(currentVolume);
			SetVolumeEvent("event:/DistanceSounds/Thunder", dB);
		}
	}

	void AudioManager::UpdateAmbientSound(float percent) {
		if (percent > 0.2 || !isGameScreen) {
			SetVolumeEvent("event:/DistanceSounds/Storm", -80.0f);

			SetVolumeEvent("event:/FrequenceSounds/Birds", PercentageToDb(currentVolume));
			SetVolumeEvent("event:/FrequenceSounds/OhOhOh", PercentageToDb(currentVolume));

			if (!isRadioOn) {
				SetVolumeEvent("event:/OST/OST Biome Chaud", PercentageToDb(currentVolume));
				SetVolumeEvent("event:/OST/OST Biome Froid", PercentageToDb(currentVolume));
			} 
		}
		else {
			const float dB = PercentageToDb(currentVolume * (1.0f - percent / 0.2f));

			SetVolumeEvent("event:/DistanceSounds/Storm", dB);

			SetVolumeEvent("event:/FrequenceSounds/Birds", -80.0f);
			SetVolumeEvent("event:/FrequenceSounds/OhOhOh", -80.0f);

			if (!isRadioOn) {
				const float dbOST = PercentageToDb(currentVolume*percent);
				SetVolumeEvent("event:/OST/OST Biome Chaud", dbOST);
				SetVolumeEvent("event:/OST/OST Biome Froid", dbOST);
			}
		}

		if (isRadioOn) {
			SetVolumeEvent("event:/OST/OST Biome Chaud", -80.0f);
			SetVolumeEvent("event:/OST/OST Biome Froid", -80.0f);
		}
	}

	void AudioManager::UpdateHeartSound(float percent) {
		if (percent > 0.05 || !isGameScreen) {
			SetVolumeEvent("event:/DistanceSounds/Heart", -80.0f);
		}
		else {
			SetVolumeEvent("event:/DistanceSounds/Heart", PercentageToDb(currentVolume));
		}
	}

	void AudioManager::UpdateRadio() {
		if (InputManager::GetInstance().IsKeyReleased(DIK_R)) {
			if (!isRadioOn) {
				PlayLoadedEvent("event:/Radio/Changement");

				if (currentRadio == 1) { PlayLoadedEvent("event:/Radio/Radio1");        SetVolumeEvent("event:/Radio/Radio1", PercentageToDb(currentVolume)); }
				else if (currentRadio == 2) { PlayLoadedEvent("event:/Radio/Radio2");   SetVolumeEvent("event:/Radio/Radio2", PercentageToDb(currentVolume)); }
				else if (currentRadio == 3) { PlayLoadedEvent("event:/Radio/Radio3");   SetVolumeEvent("event:/Radio/Radio3", PercentageToDb(currentVolume)); }

				SetVolumeEvent("event:/OST/OST Biome Chaud", -80.0f);
				SetVolumeEvent("event:/OST/OST Biome Froid", -80.0f);
			}
			else {
				if (currentRadio == 1)      { StopEvent("event:/Radio/Radio1"); }
				else if (currentRadio == 2) { StopEvent("event:/Radio/Radio2"); }
				else if (currentRadio == 3) { StopEvent("event:/Radio/Radio3"); }

				PlayLoadedEvent("event:/Radio/Changement");

				SetVolumeEvent("event:/OST/OST Biome Chaud", PercentageToDb(currentVolume));
				SetVolumeEvent("event:/OST/OST Biome Froid", PercentageToDb(currentVolume));
			}
			isRadioOn = !isRadioOn;
		}

		if (InputManager::GetInstance().IsKeyReleased(DIK_E) && isRadioOn) {
			switch (currentRadio) {

				case 1:
					StopEvent("event:/Radio/Radio1");

					PlayLoadedEvent("event:/Radio/Changement");
					PlayLoadedEvent("event:/Radio/Radio2");

					SetVolumeEvent("event:/Radio/Changement", PercentageToDb(currentVolume));
					SetVolumeEvent("event:/Radio/Radio2", PercentageToDb(currentVolume));

					currentRadio = 2;
					break;

				case 2:
					StopEvent("event:/Radio/Radio2");

					PlayLoadedEvent("event:/Radio/Changement");
					PlayLoadedEvent("event:/Radio/Radio3");

					SetVolumeEvent("event:/Radio/Changement", PercentageToDb(currentVolume));
					SetVolumeEvent("event:/Radio/Radio3", PercentageToDb(currentVolume));

					currentRadio = 3;
					break;

				case 3:
					StopEvent("event:/Radio/Radio3");

					PlayLoadedEvent("event:/Radio/Changement");
					PlayLoadedEvent("event:/Radio/Radio1");

					SetVolumeEvent("event:/Radio/Changement", PercentageToDb(currentVolume));
					SetVolumeEvent("event:/Radio/Radio1", PercentageToDb(currentVolume));

					currentRadio = 1;
					break;

				default:
					break;
			}
		}
	}

	void AudioManager::UpdateDB() {
		SetVolumeEvent("event:/Vehicles/Car Engine", PercentageToDb(currentVolume));

		SetVolumeEvent("event:/ContactSounds/Statics/Hay",          PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Statics/HardObject",   PercentageToDb(currentVolume));

		SetVolumeEvent("event:/ContactSounds/Animaux/Cow",      PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Animaux/Penguin",  PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Animaux/Bear",     PercentageToDb(currentVolume));

		SetVolumeEvent("event:/ContactSounds/GOAL",  PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Boost", PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Malus", PercentageToDb(currentVolume));

		SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight",      PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Bad",  PercentageToDb(currentVolume));
		SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Good", PercentageToDb(currentVolume));

		SetVolumeEvent("event:/OST/Defeat",     PercentageToDb(currentVolume));
		SetVolumeEvent("event:/OST/NewRecord",  PercentageToDb(currentVolume));

		if (currentRadio == 1) {      SetVolumeEvent("event:/Radio/Radio1", PercentageToDb(currentVolume)); }
		else if (currentRadio == 2) { SetVolumeEvent("event:/Radio/Radio2", PercentageToDb(currentVolume)); }
		else if (currentRadio == 3) { SetVolumeEvent("event:/Radio/Radio3", PercentageToDb(currentVolume)); }

		SetVolumeEvent("event:/Event/EruptionVolcan",   PercentageToDb(currentVolume));
		SetVolumeEvent("event:/Event/321",              PercentageToDb(currentVolume));
		SetVolumeEvent("event:/Event/Klaxon",           PercentageToDb(currentVolume));
		SetVolumeEvent("event:/Event/Go",               PercentageToDb(currentVolume));
		SetVolumeEvent("event:/Event/DecaleGo",         PercentageToDb(currentVolume));

		SetVolumeEvent("event:/Menu/Volume",   PercentageToDb(currentVolume));
		SetVolumeEvent("event:/Menu/Hover",    PercentageToDb(currentVolume));
	}

	// ==================================================================================================================================================== //
	// ===================================================================== ON ACTION ==================================================================== //
	// ==================================================================================================================================================== //

	void AudioManager::OnTitleScreen() {
		PlaySound(DataPath("Audio/Music/TitleScreen_OST.mp3"), { 0, 0, 0 }, -18.0f);
	}

	void AudioManager::OnPlay(bool isRetry) {
		StopAllChannels();
		StopAllEvents();

		OnEntryBiomeWarm();

		PlayLoadedEvent("event:/Vehicles/Car Engine");

		PlayLoadedEvent("event:/DistanceSounds/Storm");
		PlayLoadedEvent("event:/DistanceSounds/Heart");
		PlayLoadedEvent("event:/DistanceSounds/Thunder");

		if (!isRetry) { PlayLoadedEvent("event:/Event/Go"); }
	}

	void AudioManager::OnMute() {
		isMuted = !isMuted;
		if (isMuted) {
			AudioManager::GetInstance().SetVolumeAllEvents(-80.0f);
		}
		else {
			AudioManager::GetInstance().SetVolumeAllEvents(PercentageToDb(currentVolume));
		}
		implementation->Update();
	}

	void AudioManager::OnEntryBiomeWarm() {
		StopEvent("event:/OST/OST Biome Froid", false);
		StopEvent("event:/FrequenceSounds/OhOhOh", false);
		PlayLoadedEvent("event:/OST/OST Biome Chaud");
		PlayLoadedEvent("event:/FrequenceSounds/Birds");
	}

	void AudioManager::OnEntryBiomeCold() {
		StopEvent("event:/OST/OST Biome Chaud", false);
		StopEvent("event:/FrequenceSounds/Birds", false);
		PlayLoadedEvent("event:/OST/OST Biome Froid");
		PlayLoadedEvent("event:/FrequenceSounds/OhOhOh");
	}

	void AudioManager::OnVehicleEntryTunnel() {
		if (1 - SpaceManager::GetInstance().GetPercent() > 0.2) {
			PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight Good");
		}
		else {
			PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight Bad");
		}
	}

	void AudioManager::OnVehicleExitTunnel() {
		StopEvent("event:/ContactSounds/Spotlight/Spotlight Good", false);
		StopEvent("event:/ContactSounds/Spotlight/Spotlight Bad", false);

		PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight");
	}

	// ==================================================================================================================================================== //
	// ======================================================================= UTILS ====================================================================== //
	// ==================================================================================================================================================== //

	FMOD_VECTOR AudioManager::VectorToFmod(const Vector3& sourcePosition) noexcept {
		FMOD_VECTOR fmodVector;
		fmodVector.x = sourcePosition.x;
		fmodVector.y = sourcePosition.y;
		fmodVector.z = sourcePosition.z;
		return fmodVector;
	}

	float AudioManager::DbToVolume(float dB) noexcept {
		return powf(10.0f, 0.05f * dB);
	}

	float AudioManager::VolumeToDb(float volume) noexcept {
			return 20.0f * log10f(volume);
	}

	bool AudioManager::IsEventPlaying(const std::string& eventName) const {
		auto it = implementation->events.find(eventName);
		if (it == implementation->events.end())
			return false;

		FMOD_STUDIO_PLAYBACK_STATE state = FMOD_STUDIO_PLAYBACK_STOPPED;
		it->second->getPlaybackState(&state);

		return state == FMOD_STUDIO_PLAYBACK_PLAYING;
	}

	int AudioManager::ErrorCheck(FMOD_RESULT result, const std::string& eventName) {
		if (result != FMOD_OK) {
			std::cout << "FMOD ERROR " << result << "   " << eventName << std::endl;
			return 1;
		}

		// cout << "FMOD all good" << endl;

		return 0;
	}

	float AudioManager::PercentageToDb(float percentage) noexcept {
		return -40 + log10f(percentage + 1) * 40 / log10f(7);
	}

	void AudioManager::RaiseVolume() {
		if (currentVolume >= 6) return;
		currentVolume++;
		Update();
	}
	void AudioManager::DecreaseVolume() {
		if (currentVolume <= 0) return;
		currentVolume--;
		Update();
	}
} // namespace RocketRace
