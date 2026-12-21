/*
 * LoadingScreen.h
 *
 * What the engine draws while a state loads: the logo, a progress bar and the
 * controls. Registered with Game::SetLoadingScreen in main.
 *
 * Author: Isaac
 */

#ifndef GAME_LOADINGSCREEN_H_
#define GAME_LOADINGSCREEN_H_

#include <memory>

class GUIRenderer;

class LoadingScreen {
public:
	LoadingScreen();
	~LoadingScreen();

	LoadingScreen(const LoadingScreen&) = delete;
	LoadingScreen& operator=(const LoadingScreen&) = delete;

	// progress: 0 to 1
	void Draw(float progress);

private:
	std::unique_ptr<GUIRenderer> renderer;
};

#endif /* GAME_LOADINGSCREEN_H_ */
