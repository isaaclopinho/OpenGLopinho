/*
 * StaticObject.cpp
 */

#include "StaticObject.h"

StaticObject::StaticObject(Entity entity)
	: entity(entity), GameObject() {
}

StaticObject::~StaticObject() = default;

void StaticObject::Update(float dt) {
	if (animated) {
		entity.Update(dt);
	}
}

void StaticObject::Render() {
	MasterRenderer::GetInstance().ProcessEntity(&entity);
}
