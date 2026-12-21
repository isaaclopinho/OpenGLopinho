/*
 * AudioBufferManager.h
 *
 * Loads sound files once and shares their OpenAL buffers (reference counted).
 */

#ifndef AUDIOBUFFERMANAGER_H_
#define AUDIOBUFFERMANAGER_H_

#include <iostream>
#include <string>
#include <unordered_map>

#ifdef __APPLE__
#include <OpenAL/al.h>
#include <OpenAL/alc.h>
#include <SDL2/SDL_mixer.h>
#else
#include <al.h>
#include <alc.h>
#include <SDL_mixer.h>
#endif

class AudioBufferManager {
public:
	static ALuint GetBuffer(std::string path, bool mono = true);
	static void ReleaseBuffer(std::string path);

private:
	static void GenerateNewBuffer(std::string path, bool mono = true);

	static std::unordered_map<std::string, ALuint> bufferMap;
	static std::unordered_map<ALuint, int> userCount;
};

#endif /* AUDIOBUFFERMANAGER_H_ */
