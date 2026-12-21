/*
 * LevelState.h
 *
 * Level 1, "The night raid": the samurai cuts through the occupied town towards the
 * conquerors' pyramid. Patrols that teach the moves, two arenas closed by energy barriers
 * (waves of grunts, brutes and spitters), a plasma trench crossed on crates and moving
 * platforms, a barricade to climb, three shrines (checkpoints) and the torii gate to the
 * pyramid. The music follows the danger: the quiet street, rising drums near a fight, the
 * taiko battle layers (more enemies, more drums) and a closing hit when an area is clear.
 */

#ifndef GAME_LEVELSTATE_H_
#define GAME_LEVELSTATE_H_

#include <memory>
#include <string>
#include <vector>

#include "../engine/AudioSource.h"
#include "GameplayState.h"

class Barrier;

class LevelState : public GameplayState {
public:
	LevelState();
	~LevelState() override;

protected:
	void UpdateGameplay(float dt) override;
	void OnPlayerRespawn() override;

private:
	struct Spawn {
		EnemyKind kind;
		glm::vec3 position;
	};
	// Enemies that appear when the player gets close (no barriers)
	struct Encounter {
		float triggerZ;
		std::vector<Spawn> spawns;
		std::string hint; // shown when it starts ("" for none)
		bool started = false;
	};
	// A stretch of street closed by two barriers until all its waves fall
	struct Arena {
		float startZ, endZ;
		std::vector<std::vector<Spawn>> waves;
		std::string objective;
		Barrier* entry = nullptr;
		Barrier* exit = nullptr;
		int wave = -1; // -1: not started
		float waveDelay = 0;
		bool cleared = false;
	};
	enum class Mood { EXPLORE, TENSION, COMBAT };

	void BuildTown();
	void BuildCourse();
	void UpdateEncounters();
	void UpdateArenas(float dt);
	void UpdateObjectives();
	void UpdateMusic(float dt);
	void RemoveEnemiesAndOrbs();
	int AliveInGroup(int group) const;
	float DistanceToNextFight() const;
	void StopMusic();

	std::vector<Encounter> encounters;
	std::vector<Arena> arenas;
	int activeArena = -1;
	float gateZ = 690;
	bool leaving = false;
	float leaveTimer = 0;
	int objectiveStep = -1;
	bool shownJumpHint = false;
	bool shownPlungeHint = false;

	// music
	std::unique_ptr<AudioSource> street, combat, combatEnd;
	std::unique_ptr<AudioSource> buildups[6];
	std::unique_ptr<AudioSource> taikos[5];
	Mood mood = Mood::EXPLORE;
	float barClock = 0; // the drum loops' bars: layers switch on a bar
	int taiko = -1;
	bool musicStarted = false;
};

#endif /* GAME_LEVELSTATE_H_ */
