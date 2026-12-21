
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include "Game.h"
#include <stdexcept>

#ifdef _WIN32
// On laptops with two GPUs (NVIDIA Optimus / AMD switchable graphics), ask the
// driver for the dedicated GPU; otherwise the game runs on the integrated one
extern "C" {
	__declspec(dllexport) unsigned long NvOptimusEnablement = 1;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

// Command line: --menu, --level or --boss start there directly (skipping the intro videos);
// --dev enables the debug keys (O kills all enemies, H loses HP, P prints the position...)
int main(int argc, char **argv) {
	std::string startAt;
	bool devMode = false;
	for (int i = 1; i < argc; i++) {
		const std::string arg = argv[i];
		if (arg == "--menu" || arg == "--level" || arg == "--boss")
			startAt = arg.substr(2);
		else if (arg == "--dev")
			devMode = true;
	}

	try {
		Game game("Shogun", 1280, 720, devMode);
		game.Run(startAt);
	} catch (const std::exception&) {
		return 1; // start-up failed: the error was already shown
	}
	return 0;
}
