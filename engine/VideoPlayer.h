/*
 * VideoPlayer.h
 *
 * Plays an Ogg Theora video (with sound) on the window, until it ends or a key
 * is pressed.
 */

#ifndef VIDEOPLAYER_H_
#define VIDEOPLAYER_H_

#ifdef __APPLE__
#include <SDL2/SDL.h>
#include <sys/uio.h>
#else
#include <SDL.h>
#include <io.h>
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../third_party/theoraplay/theoraplay.h"

using AudioQueue = struct AudioQueue {
	const THEORAPLAY_AudioPacket* audio;
	int offset;
	struct AudioQueue* next;
};

class VideoPlayer {
public:
	VideoPlayer();
	~VideoPlayer();
	static void ResetVars();
	static void SDLCALL AudioCallback(void* userdata, Uint8* stream, int len);
	static void QueueAudio(const THEORAPLAY_AudioPacket* audio);
	static void Playfile(const char* fname, SDL_Window* screen, SDL_Renderer* renderer);
};

#endif /* VIDEOPLAYER_H_ */
