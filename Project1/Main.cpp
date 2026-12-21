
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include "Game.h"

#ifdef _WIN32
// On laptops with two GPUs (NVIDIA Optimus / AMD switchable graphics), ask the
// driver for the dedicated GPU; otherwise the game runs on the integrated one
extern "C" {
	__declspec(dllexport) unsigned long NvOptimusEnablement = 1;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

// Command line: --menu, --level or --boss start there directly (skipping the intro videos)
int main(int argc, char **argv) {
	std::string startAt;
	for (int i = 1; i < argc; i++) {
		const std::string arg = argv[i];
		if (arg == "--menu" || arg == "--level" || arg == "--boss")
			startAt = arg.substr(2);
	}

	Game("Shogun", 1280, 720).Run(startAt);

	return 0;
}
