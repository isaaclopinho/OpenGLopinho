/*
 * BossState.h
 *
 * The fight with the King on top of the pyramid, under the eclipse: a stone terrace
 * ringed by braziers and a low wall, the void beyond it. Dying restarts the fight; his
 * fall plays the ending and returns to the menu.
 */

#ifndef GAME_BOSSSTATE_H_
#define GAME_BOSSSTATE_H_

#include <memory>

#include "../engine/AudioSource.h"
#include "GameplayState.h"

class Boss;

class BossState : public GameplayState {
public:
	BossState();
	~BossState() override;

protected:
	void UpdateGameplay(float dt) override;
	void OnPlayerRespawn() override;

private:
	void BuildArena();

	Boss* boss;
	std::unique_ptr<AudioSource> music;
	float victoryTimer = -1;
};

#endif /* GAME_BOSSSTATE_H_ */
