/*
 * StaticObject.h
 *
 * A game object that only draws an entity.
 */

#ifndef STATICOBJECT_H_
#define STATICOBJECT_H_

#include "GameObject.h"
#include "MasterRenderer.h"

class StaticObject : public GameObject {
public:
	Entity entity;
	bool animated = false;
	StaticObject(Entity entity);
	~StaticObject();
	void Update(float dt) override;
	void Render() override;
};

#endif /* STATICOBJECT_H_ */
