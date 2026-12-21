/*
 * VideoPlayer.cpp
 */

#include "VideoPlayer.h"

#include "Game.h"
#include "Resources.h"

static Uint32 baseticks = 0;

static volatile AudioQueue* audio_queue = nullptr;
static volatile AudioQueue* audio_queue_tail = nullptr;

void VideoPlayer::ResetVars() {
	baseticks = 0;
	audio_queue = nullptr;
	audio_queue_tail = nullptr;
}

void SDLCALL VideoPlayer::AudioCallback(void* userdata, Uint8* stream, int len) {
	Sint16* dst = (Sint16*)stream;

	while (audio_queue && (len > 0)) {
		volatile AudioQueue* item = audio_queue;
		AudioQueue* next = item->next;
		const int channels = item->audio->channels;

		const float* src = item->audio->samples + (item->offset * channels);
		int cpy = (item->audio->frames - item->offset) * channels;
		int i;

		if (cpy > (len / sizeof(Sint16))) {
			cpy = len / sizeof(Sint16);
		}

		for (i = 0; i < cpy; i++) {
			const float val = *(src++);
			if (val < -1.0f) {
				*(dst++) = -32768;
			} else if (val > 1.0f) {
				*(dst++) = 32767;
			} else {
				*(dst++) = (Sint16)(val * 32767.0f);
			}
		}

		item->offset += (cpy / channels);
		len -= cpy * sizeof(Sint16);

		if (item->offset >= item->audio->frames) {
			THEORAPLAY_freeAudio(item->audio);
			SDL_free((void*)item);
			audio_queue = next;
		}
	}

	if (!audio_queue) {
		audio_queue_tail = nullptr;
	}

	if (len > 0) {
		memset(dst, '\0', len);
	}
}

void VideoPlayer::QueueAudio(const THEORAPLAY_AudioPacket* audio) {
	AudioQueue* item = (AudioQueue*)SDL_malloc(sizeof(AudioQueue));
	if (!item) {
		THEORAPLAY_freeAudio(audio);
		return;
	}

	item->audio = audio;
	item->offset = 0;
	item->next = nullptr;

	SDL_LockAudio();
	if (audio_queue_tail) {
		audio_queue_tail->next = item;
	} else {
		audio_queue = item;
	}
	audio_queue_tail = item;
	SDL_UnlockAudio();
}

void VideoPlayer::Playfile(const char* fname, SDL_Window* screen, SDL_Renderer* renderer) {
	// The SDL renderer uses its own OpenGL context: give the game's back at the end
	SDL_GLContext gameContext = SDL_GL_GetCurrentContext();

	THEORAPLAY_Decoder* decoder = THEORAPLAY_startDecodeFile(Resources::Path(fname).c_str(), 30, THEORAPLAY_VIDFMT_IYUV);
	const THEORAPLAY_VideoFrame* video = nullptr;
	const THEORAPLAY_AudioPacket* audio = nullptr;
	SDL_Texture* texture = nullptr;
	SDL_AudioSpec spec;
	SDL_Event event;
	Uint32 framems = 0;
	int initfailed = 0;
	int quit = 0;
	int skipped = 0;

	while (!audio || !video) {
		if (!audio) {
			audio = THEORAPLAY_getAudio(decoder);
		}
		if (!video) {
			video = THEORAPLAY_getVideo(decoder);
		}
		SDL_Delay(10);
	}

	int width = video->width;
	int height = video->height;

	framems = (video->fps == 0.0) ? 0 : ((Uint32)(1000.0 / video->fps));

	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_IYUV, SDL_TEXTUREACCESS_STREAMING, video->width,
		video->height);

	initfailed = quit = (!screen || !texture);

	memset(&spec, '\0', sizeof(SDL_AudioSpec));
	spec.freq = audio->freq;
	spec.format = AUDIO_S16SYS;
	spec.channels = audio->channels;
	spec.samples = 2048;
	spec.callback = AudioCallback;
	initfailed = quit = (initfailed || (SDL_OpenAudio(&spec, nullptr) != 0));

	void* pixels = nullptr;
	int pitch = 0;

	while (audio) {
		QueueAudio(audio);
		audio = THEORAPLAY_getAudio(decoder);
	}

	baseticks = SDL_GetTicks();

	if (!quit) {
		SDL_PauseAudio(0);
	}

	int contador = 0;

	while (!quit && THEORAPLAY_isDecoding(decoder)) {
		contador++;
		const Uint32 now = SDL_GetTicks() - baseticks;

		if (!video) {
			video = THEORAPLAY_getVideo(decoder);
		}

		if (video && (video->playms <= now)) {
			if (framems && ((now - video->playms) >= framems)) {
				const THEORAPLAY_VideoFrame* last = video;
				while ((video = THEORAPLAY_getVideo(decoder)) != nullptr) {
					THEORAPLAY_freeVideo(last);
					last = video;
					if ((now - video->playms) < framems) {
						break;
					}
				}

				if (!video) {
					video = last;
				}
			}

			SDL_LockTexture(texture, nullptr, &pixels, &pitch);
			const int w = video->width;
			const int h = video->height;
			const Uint8* y = (const Uint8*)video->pixels;
			const Uint8* u = y + (w * h);
			const Uint8* v = u + ((w / 2) * (h / 2));
			Uint8* dst = (Uint8*)pixels;

			for (int i = 0; i < h; i++, y += w, dst += pitch) {
				memcpy(dst, y, w);
			}

			for (int i = 0; i < h / 2; i++, u += w / 2, dst += pitch / 2) {
				memcpy(dst, u, w / 2);
			}

			for (int i = 0; i < h / 2; i++, v += w / 2, dst += pitch / 2) {
				memcpy(dst, v, w / 2);
			}

			SDL_UnlockTexture(texture);

			THEORAPLAY_freeVideo(video);
			video = nullptr;
		} else {
			SDL_Delay(10);
		}

		if (contador >= 7) {
			while ((audio = THEORAPLAY_getAudio(decoder)) != nullptr) {
				QueueAudio(audio);
			}

			while (screen && SDL_PollEvent(&event)) {
				switch (event.type) {
				case SDL_QUIT:
					// closing the window: stop the video and let the game quit normally
					Game::GetInstance()->RequestQuit();
					quit = skipped = 1;
					break;

				case SDL_KEYDOWN:
					// Esc, Space or Enter skip the video
					if (!event.key.repeat && (event.key.keysym.sym == SDLK_ESCAPE || event.key.keysym.sym == SDLK_SPACE || event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER)) {
						quit = skipped = 1;
					}
					break;
				}
			}
			SDL_RenderClear(renderer);
			SDL_RenderCopy(renderer, texture, nullptr, nullptr);
			SDL_RenderPresent(renderer);
		}
	}

	while (!quit) {
		SDL_LockAudio();
		quit = (audio_queue == nullptr);
		SDL_UnlockAudio();
		if (!quit) {
			SDL_Delay(100);
		}
	}

	if (skipped) {
		printf("video skipped\n");
	} else if (initfailed) {
		printf("Initialization failed!\n");
	} else if (THEORAPLAY_decodingError(decoder)) {
		printf("There was an error decoding this file!\n");
	} else {
		printf("done with this file!\n");
	}

	if (texture) {
		SDL_DestroyTexture(texture);
	}
	if (video) {
		THEORAPLAY_freeVideo(video);
	}
	if (audio) {
		THEORAPLAY_freeAudio(audio);
	}
	if (decoder) {
		THEORAPLAY_stopDecode(decoder);
	}
	SDL_CloseAudio();
	// After a skip, audio packets are still queued: free them (the callback no longer runs)
	while (audio_queue) {
		volatile AudioQueue* item = audio_queue;
		audio_queue = item->next;
		THEORAPLAY_freeAudio(item->audio);
		SDL_free((void*)item);
	}
	ResetVars();
	if (gameContext) {
		SDL_GL_MakeCurrent(screen, gameContext);
	}
}
