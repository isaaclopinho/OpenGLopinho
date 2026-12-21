/*
 * main.cpp
 *
 * Entry point: reads the command line and runs the game from the chosen state.
 */

#include <stdexcept>
#include <string>

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif

#include "../engine/Game.h"
#include "BossState.h"
#include "IntroState.h"
#include "LevelState.h"
#include "LoadingScreen.h"
#include "MainMenuState.h"
#include "Player.h"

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
int main(int argc, char** argv) {
	std::string startAt;
	bool devMode = false;
	for (int i = 1; i < argc; i++) {
		const std::string arg = argv[i];
		if (arg == "--menu" || arg == "--level" || arg == "--boss") {
			startAt = arg.substr(2);
		} else if (arg == "--dev") {
			devMode = true;
		}
	}

	try {
		Game game("Shogun", 1280, 720, devMode);
		LoadingScreen loadingScreen; // destroyed before the game (it holds OpenGL objects)
		game.SetLoadingScreen([&loadingScreen](float progress) { loadingScreen.Draw(progress); });

		State* first = nullptr;
		if (startAt == "menu") {
			first = new MainMenuState();
		} else if (startAt == "level") {
			first = new LevelState();
		} else if (startAt == "boss") {
			first = new BossState();
		} else {
			first = new IntroState(); // intro video, then the menu
		}
		game.Run(first);
		Player::DestroyInstance(); // outlives the states; must go before the game's contexts
	} catch (const std::exception&) {
		return 1; // start-up failed: the error was already shown
	}
	return 0;
}
