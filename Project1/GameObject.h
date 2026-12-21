#pragma once

#include <iostream>
#include <string>
#include <btBulletDynamicsCommon.h>
#include <btBulletCollisionCommon.h>


class GameObject {

public:
	bool remove = false;
	std::string type;
	// false for objects that outlive the state holding them (the Player singleton):
	// the state then doesn't delete them
	bool ownedByState = true;
	GameObject() { type = "GameObject"; };
	virtual ~GameObject() = default; // objects are deleted through GameObject pointers
	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
	bool Remove() { return remove; };
	bool Is(std::string str) { return str == type; };
    void RequestRemove(){ remove = true;};
};
