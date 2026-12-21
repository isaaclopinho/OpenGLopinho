/*
 * GameObject.h
 *
 * Base class of everything a State updates and renders.
 */

#ifndef GAMEOBJECT_H_
#define GAMEOBJECT_H_

#include <iostream>
#include <string>

#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

class GameObject {
public:
	bool remove = false;
	// false for objects that outlive the state holding them (the Player singleton):
	// the state then doesn't delete them
	bool ownedByState = true;
	GameObject() = default;
	virtual ~GameObject() = default; // objects are deleted through GameObject pointers
	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
	bool Remove() { return remove; };
	// Type checks without strings: obj->Is<Enemy>(), obj->As<Enemy>()
	template <typename T>
	bool Is() const {
		return dynamic_cast<const T*>(this) != nullptr;
	}
	template <typename T>
	T* As() {
		return dynamic_cast<T*>(this);
	}
	void RequestRemove() { remove = true; };
};

#endif /* GAMEOBJECT_H_ */
