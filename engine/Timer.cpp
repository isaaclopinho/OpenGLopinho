/*
 * Timer.cpp
 *
 * Author: Thiago Dantas
 */

#include "Timer.h"

#include <cstdio>

Timer::Timer(float cooldown)
	: cooldown(cooldown), currentTime(0) {
}

void Timer::Reset() {
	currentTime = 0;
}
bool Timer::IsInCooldown() {
	return currentTime < cooldown;
}

// Starts counting again up to the new limit
void Timer::SetCooldown(float cooldown) {
	this->cooldown = cooldown;
	currentTime = 0;
}
void Timer::Update(float dt) {
	currentTime += dt;
}
