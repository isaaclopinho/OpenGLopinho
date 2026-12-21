/*
 * InputManager.h
 *
 * Keyboard, mouse and game controller state, updated once per frame.
 */

#ifndef INPUTMANAGER_H_
#define INPUTMANAGER_H_

// Xbox 360 controller buttons and axes (SDL game controller indices)
constexpr int MAXAXIS = 32768;
constexpr int X360_A = 0;
constexpr int X360_B = 1;
constexpr int X360_X = 2;
constexpr int X360_Y = 3;
constexpr int X360_BACK = 4;
constexpr int X360_HOME = 5;
constexpr int X360_START = 6;
constexpr int X360_LS = 7;
constexpr int X360_RS = 8;
constexpr int X360_LB = 9;
constexpr int X360_RB = 10;
constexpr int X360_DPADUP = 11;
constexpr int X360_DPADDOWN = 12;
constexpr int X360_DPADLEFT = 13;
constexpr int X360_DPADRIGHT = 14;
// EIXOS
constexpr int X360_LEFTSTICK_X = 0;
constexpr int X360_LEFTSTICK_Y = 1;
constexpr int X360_RIGHTSTICK_X = 2;
constexpr int X360_RIGHTSTICK_Y = 3;
constexpr int X360_LT = 4;
constexpr int X360_RT = 5;

#include <cstdlib>
#include <unordered_map>

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif

class InputManager {
private:
	bool mouseState[6];
	int mouseUpdate[6];

	bool controllerButtonState[15];
	int controllerButtonUpdate[15];

	float controllerAxisValues[6];

	bool quitRequested;
	int mouseX;
	int mouseY;
	int updateCounter;
	std::unordered_map<int, bool> keyState;
	std::unordered_map<int, int> keyUpdate;
	// frame in which each key / button was last pressed and released: a press and a release
	// in the same frame (a quick tap) used to cancel out and the press was lost
	std::unordered_map<int, int> keyPressFrame, keyReleaseFrame;
	int mousePressFrame[6] = {}, mouseReleaseFrame[6] = {};
	SDL_GameController* controller = nullptr; // opened when a controller is connected
	int mouseDeltaX = 0, mouseDeltaY = 0; // relative mouse motion this frame
	bool focusLost = false; // the window lost focus this frame

public:
	InputManager()
		: quitRequested(false), mouseX(0), mouseY(0), updateCounter(0) {
		for (int i = 0; i < 6; i++) {
			mouseState[i] = mouseUpdate[i] = controllerAxisValues[i] = 0;
		}
		for (int x = 0; x < 15; x++) {
			controllerButtonState[x] = false;
			controllerButtonUpdate[x] = 0;
		}
	}

	~InputManager() = default;

	static InputManager& GetInstance() {
		static InputManager inputManager;
		return inputManager;
	}

	void Update() {
		SDL_Event event;
		SDL_GetMouseState(&mouseX, &mouseY);
		quitRequested = false;
		updateCounter++;
		mouseDeltaX = mouseDeltaY = 0;
		focusLost = false;

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) {
				quitRequested = true;
			}
			// (a huge jump is the cursor warp when relative mode turns on, not a real motion)
			if (event.type == SDL_MOUSEMOTION && std::abs(event.motion.xrel) < 300 && std::abs(event.motion.yrel) < 300) {
				mouseDeltaX += event.motion.xrel;
				mouseDeltaY += event.motion.yrel;
			}
			if (event.type == SDL_CONTROLLERDEVICEADDED && controller == nullptr) {
				controller = SDL_GameControllerOpen(event.cdevice.which);
			}
			if (event.type == SDL_CONTROLLERDEVICEREMOVED && controller != nullptr && event.cdevice.which == SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller))) {
				SDL_GameControllerClose(controller);
				controller = nullptr;
			}
			if ((event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) && event.button.button < 6) {
				const bool down = event.type == SDL_MOUSEBUTTONDOWN;
				mouseState[event.button.button] = down;
				mouseUpdate[event.button.button] = updateCounter;
				(down ? mousePressFrame : mouseReleaseFrame)[event.button.button] = updateCounter;
			}
			// (repeat is a keyboard field: only read it for keyboard events)
			if (event.type == SDL_KEYDOWN && !event.key.repeat) {
				keyState[event.key.keysym.sym] = true;
				keyUpdate[event.key.keysym.sym] = updateCounter;
				keyPressFrame[event.key.keysym.sym] = updateCounter;
			}
			if (event.type == SDL_KEYUP) {
				keyState[event.key.keysym.sym] = false;
				keyUpdate[event.key.keysym.sym] = updateCounter;
				keyReleaseFrame[event.key.keysym.sym] = updateCounter;
			}
			// losing focus (Alt+Tab) never delivers the key-ups: release everything
			if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
				focusLost = true;
				ResetState();
				for (bool& m : mouseState) {
					m = false;
				}
			}
		}

		UpdateController();
	}

	void ResetState() {
		for (auto& t : keyState) {
			t.second = false;
		}
	}

	bool KeyPress(int key) {
		auto it = keyPressFrame.find(key);
		return it != keyPressFrame.end() && it->second == updateCounter;
	}

	bool KeyRelease(int key) {
		auto it = keyReleaseFrame.find(key);
		return it != keyReleaseFrame.end() && it->second == updateCounter;
	}

	bool IsKeyDown(int key) {
		return keyState[key];
	}

	bool MousePress(int key) {
		return key >= 0 && key < 6 && mousePressFrame[key] == updateCounter;
	}

	bool MouseRelease(int key) {
		return key >= 0 && key < 6 && mouseReleaseFrame[key] == updateCounter;
	}

	bool IsMouseDown(int key) {
		return mouseState[key];
	}

	bool FocusLost() const { return focusLost; }
	int GetMouseDeltaX() { return mouseDeltaX; }
	int GetMouseDeltaY() { return mouseDeltaY; }
	int GetMouseX() {
		return mouseX;
	}

	int GetMouseY() {
		return mouseY;
	}

	bool QuitRequested() {
		return quitRequested;
	}

	bool ControllerButtonPress(int key) {
		if (controllerButtonUpdate[key] == updateCounter) {
			return controllerButtonState[key];
		} else {
			return false;
		}
	}

	bool ControllerButtonRelease(int key) {
		if (controllerButtonUpdate[key] == updateCounter) {
			return !controllerButtonState[key];
		} else {
			return false;
		}
	}

	bool IsControllerButtonDown(int key) {
		return controllerButtonState[key];
	}

	float ControllerAxisValue(int value) {
		return controllerAxisValues[value];
	}

	void UpdateController() {
		for (int i = 0; i < 15; i++) {
			if (SDL_GameControllerGetButton(controller, (SDL_GameControllerButton)i)) {
				if (!controllerButtonState[i]) {
					controllerButtonState[i] = true;
					controllerButtonUpdate[i] = updateCounter;
				}
			} else {
				if (controllerButtonState[i]) {
					controllerButtonState[i] = false;
					controllerButtonUpdate[i] = updateCounter;
				}
			}
		}

		// Percorre os eixos
		for (int i = 0; i < 6; i++) {
			controllerAxisValues[i] = SDL_GameControllerGetAxis(controller, (SDL_GameControllerAxis)i) / (float)MAXAXIS;
		}
	}
};

#endif /* INPUTMANAGER_H_ */
