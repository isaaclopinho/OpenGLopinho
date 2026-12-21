/*
 * AudioBufferManager.cpp
 */

#include "AudioBufferManager.h"

#include <vector>

#include "Resources.h"

std::unordered_map<std::string, ALuint> AudioBufferManager::bufferMap;
std::unordered_map<ALuint, int> AudioBufferManager::userCount;

ALuint AudioBufferManager::GetBuffer(std::string path, bool mono) {
	if (bufferMap.find(path) == bufferMap.end()) {
		GenerateNewBuffer(path, mono);
	}
	userCount[bufferMap[path]]++;
	return bufferMap[path];
}

void AudioBufferManager::ReleaseBuffer(std::string path) {
	auto it = bufferMap.find(path);
	if (it == bufferMap.end()) {
		return;
	}
	if (--userCount[it->second] <= 0) {
		userCount.erase(it->second);
		alDeleteBuffers(1, &it->second);
		bufferMap.erase(it);
	}
}

void AudioBufferManager::GenerateNewBuffer(std::string path, bool mono) {
	ALuint newBuffer;
	alGenBuffers(1, &newBuffer);

	// SDL_mixer converts every file to the format the mixer was opened with (16-bit,
	// stereo by default): ask for it instead of assuming. Uploading that stereo data as
	// AL_FORMAT_MONO16 made "mono" sounds play twice as long, an octave lower.
	int frequency = MIX_DEFAULT_FREQUENCY, channels = 2;
	Uint16 format = AUDIO_S16SYS;
	Mix_QuerySpec(&frequency, &format, &channels);

	Mix_Chunk* sound = Mix_LoadWAV(Resources::Path(path).c_str());
	if (!sound || format != AUDIO_S16SYS || (channels != 1 && channels != 2)) {
		fprintf(stderr, "Could not load sound %s: %s\n", path.c_str(), sound ? "unsupported mixer format" : Mix_GetError());
		const Sint16 silence = 0;
		alBufferData(newBuffer, AL_FORMAT_MONO16, &silence, sizeof(silence), frequency);
		if (sound) {
			Mix_FreeChunk(sound);
		}
	} else if (mono && channels == 2) {
		// mono requested (positional sounds): average the two channels
		const Sint16* stereo = reinterpret_cast<const Sint16*>(sound->abuf);
		std::vector<Sint16> downmix(sound->alen / 4);
		for (size_t i = 0; i < downmix.size(); i++) {
			downmix[i] = (Sint16)(((int)stereo[2 * i] + (int)stereo[2 * i + 1]) / 2);
		}
		alBufferData(newBuffer, AL_FORMAT_MONO16, downmix.data(), (ALsizei)(downmix.size() * sizeof(Sint16)), frequency);
		Mix_FreeChunk(sound);
	} else {
		alBufferData(newBuffer, channels == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16, sound->abuf, (ALsizei)sound->alen, frequency);
		Mix_FreeChunk(sound);
	}

	bufferMap[path] = newBuffer;
	userCount[bufferMap[path]] = 0;
}
