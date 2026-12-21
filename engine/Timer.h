/*
 * Timer.h
 *
 * Counts time up to a limit.
 *
 * Author: Thiago Dantas
 */

#ifndef TIMER_H_
#define TIMER_H_

class Timer {
	float currentTime;
	float cooldown;

public:
	Timer(float cooldown);
	void Reset();
	bool IsInCooldown();
	void SetCooldown(float cooldown);
	void Update(float dt);
};

#endif /* TIMER_H_ */
