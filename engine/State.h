/*
 * State.h
 *
 * A screen of the game (menu, level...): owns its game objects, which are
 * removed at the end of the frame.
 */

#ifndef STATE_H_
#define STATE_H_

#include <functional>
#include <memory>
#include <vector>

#include "GameObject.h"

class State {
protected:
	std::vector<GameObject*> gameObjects;
	// removed last frame: deleted at the next collection, since other objects (a hitbox
	// following its owner, ...) may still have looked at them during that frame
	std::vector<GameObject*> graveyard;

	bool remove;

	// Takes the objects flagged for removal out of the list (onRemoved lets the state take
	// them out of its physics world) and deletes the ones removed at the previous call
	void CollectRemoved(const std::function<void(GameObject*)>& onRemoved) {
		for (GameObject* go : graveyard) {
			if (go->ownedByState) {
				delete go;
			}
		}
		graveyard.clear();
		for (int i = (int)gameObjects.size() - 1; i >= 0; i--) {
			if (gameObjects[i]->Remove()) {
				onRemoved(gameObjects[i]);
				graveyard.push_back(gameObjects[i]);
				gameObjects.erase(gameObjects.begin() + i);
			}
		}
	}

public:
	State() { remove = false; };
	virtual ~State() {
		for (GameObject* go : gameObjects) {
			if (go->ownedByState) {
				delete go;
			}
		}
		for (GameObject* go : graveyard) {
			if (go->ownedByState) {
				delete go;
			}
		}
		gameObjects.clear();
		graveyard.clear();
	};

	bool ShouldRemove() { return remove; };

	void AddGameObject(GameObject* go) { gameObjects.emplace_back(go); };
	const std::vector<GameObject*>& GetGameObjects() const { return gameObjects; }

	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
};

#endif /* STATE_H_ */
