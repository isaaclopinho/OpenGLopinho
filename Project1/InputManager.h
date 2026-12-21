//X360 CONTROLLER
//BOTÕES
#define MAXAXIS 32768
#define X360_A 0
#define X360_B 1
#define X360_X 2
#define X360_Y 3
#define X360_BACK 4
#define X360_HOME 5
#define X360_START 6
#define X360_LS 7
#define X360_RS 8
#define X360_LB 9
#define X360_RB 10
#define X360_DPADUP 11
#define X360_DPADDOWN 12
#define X360_DPADLEFT 13
#define X360_DPADRIGHT 14
//EIXOS
#define X360_LEFTSTICK_X 0
#define X360_LEFTSTICK_Y 1
#define X360_RIGHTSTICK_X 2
#define X360_RIGHTSTICK_Y 3
#define X360_LT 4
#define X360_RT 5


#pragma once
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <unordered_map>
#include <cstdlib>


class InputManager
{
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
	SDL_GameController *controle = nullptr; // opened when a controller is connected
	int mouseDeltaX = 0, mouseDeltaY = 0;    // relative mouse motion this frame
	bool focusLost = false;                  // the window lost focus this frame

public:
	
	InputManager() : quitRequested(false), mouseX(0), mouseY(0), updateCounter(0) {
		for (int i = 0; i < 6; i++)
			mouseState[i] = mouseUpdate[i] = controllerAxisValues[i] = 0;
		for(int x = 0; x < 15; x++){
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

		// SDL_PollEvent retorna 1 se encontrar eventos, zero caso contrário
		while (SDL_PollEvent(&event)) {
			// Se o evento for quit, setar a flag para terminação
			if (event.type == SDL_QUIT) {
				quitRequested = true;
			}
			// (a huge jump is the cursor warp when relative mode turns on, not a real motion)
			if (event.type == SDL_MOUSEMOTION && std::abs(event.motion.xrel) < 300 && std::abs(event.motion.yrel) < 300) {
				mouseDeltaX += event.motion.xrel;
				mouseDeltaY += event.motion.yrel;
			}
			if (event.type == SDL_CONTROLLERDEVICEADDED && controle == nullptr) {
				controle = SDL_GameControllerOpen(event.cdevice.which);
			}
			if (event.type == SDL_CONTROLLERDEVICEREMOVED && controle != nullptr
				&& event.cdevice.which == SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controle))) {
				SDL_GameControllerClose(controle);
				controle = nullptr;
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
				for (bool& m : mouseState) m = false;
			}
		}

		UpdateController();
	}

	void ResetState() {
		for(auto& t : keyState)
			t.second = false;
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
		return  keyState[key];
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

	bool ControllerButtonPress(int key){
    if(controllerButtonUpdate[key] == updateCounter){
        return controllerButtonState[key];
    }
    else{
        return false;
    }
	}

	bool ControllerButtonRelease(int key){
	    if(controllerButtonUpdate[key] == updateCounter){
	        return !controllerButtonState[key];
	    }
	    else{
	        return false;
	    }
	}

	bool IsControllerButtonDown(int key){
	    return controllerButtonState[key];
	}

	float ControllerAxisValue(int value){
	    return controllerAxisValues[value];
	}

	void UpdateController(){
	    
	//    if(SDL_GameControllerGetAttached(controle) == SDL_TRUE){
	//        cout << "controle conectado" << endl;
	//    }
	//    else{
	//        cout << "controle não conectado" << endl;
	//    }

	    
	    //Percorre os botões
	    for (int i = 0; i < 15; i++){
	        if(SDL_GameControllerGetButton(controle, (SDL_GameControllerButton)i)){
	            if(!controllerButtonState[i]){
	                controllerButtonState[i] = true;
	                controllerButtonUpdate[i] = updateCounter;
	            }
	        }
	        else{
	            if(controllerButtonState[i]){
	                controllerButtonState[i] = false;
	                controllerButtonUpdate[i] = updateCounter;
	            }
	        }
	    }
	    
	    //Percorre os eixos
	    for(int i = 0; i < 6; i++){
	        controllerAxisValues[i] = SDL_GameControllerGetAxis(controle, (SDL_GameControllerAxis)i) / (float)MAXAXIS;
	    }
	    
	}

};

