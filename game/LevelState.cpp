/*
 * LevelState.cpp
 */

#include "LevelState.h"

#include <cmath>

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "../engine/Loader.h"
#include "../engine/StaticObject.h"
#include "BossState.h"
#include "Config.h"
#include "Enemy.h"
#include "Player.h"
#include "Projectile.h"
#include "Props.h"

namespace {
constexpr float FLOOR_TOP = 1.0f;
constexpr float START_Z = -700.0f;
constexpr int ARENA_GROUP = 100;
constexpr float BAR = 4.304f; // one bar of the taiko loops, in seconds

glm::vec3 At(float x, float z) {
	return glm::vec3(x, FLOOR_TOP + 7.0f, z);
}
} // namespace

LevelState::LevelState()
	: GameplayState("blood_moon", glm::vec4(0.20f, 0.05f, 0.06f, 0.0022f)) {
	// night: dim violet moonlight, red street lamps
	sun = DirectionalLight(glm::vec3(0.35f, 0.9f, -0.5f), glm::vec3(0.30f, 0.21f, 0.27f), glm::vec3(0.5f, 0.36f, 0.42f), glm::vec3(0.2f));
	MasterRenderer::GetInstance().it = 0.62f;

	BuildTown();
	BuildCourse();

	SetRespawnPoint(At(0, START_Z));
	player->ResetForNewLevel(Maths::GlmToBullet(At(0, START_Z)));
	player->limitX = glm::vec2(-48, 48);
	player->limitZ = glm::vec2(-760, 700);
	killHeight = -40;

	street = std::make_unique<AudioSource>("music/street.wav", true, false);
	combat = std::make_unique<AudioSource>("music/combat.wav", true, false);
	combatEnd = std::make_unique<AudioSource>("music/combat_taiko_end.wav", false, false);
	for (int i = 0; i < 6; ++i) {
		buildups[i] = std::make_unique<AudioSource>("music/buildup_" + std::to_string(i + 1) + ".wav", true, false);
	}
	for (int i = 0; i < 5; ++i) {
		taikos[i] = std::make_unique<AudioSource>("music/combat_taiko_" + std::to_string(i + 1) + ".wav", true, false);
	}

	hud.SetObjective("objective_streets");
	hud.ShowHint("hint_attack", 6.0f);
	FinishLoading();
}

LevelState::~LevelState() {
	StopMusic();
}

// ---------------------------------------------------------------- stage

void LevelState::BuildTown() {
	// the street (visual) and its floor (physics)
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street/street.dae"), glm::vec3(0, 0, 0), glm::vec3(-90, 0, 0), glm::vec3(1500), "", true)));
	Prop* floor = new Prop("stone_block", glm::vec3(0, 0, 0), glm::vec3(200, FLOOR_TOP, 1000));
	floor->entity->visible = false;
	AddBody(floor, Config::LAYER_FLOOR, -1);

	// the houses on both sides (two blocks of the same row)
	auto house = [&](const char* model, glm::vec3 p, float yaw, glm::vec3 scale) {
		AddGameObject(new StaticObject(Entity(Loader::LoadModel(std::string("models/") + model + "/" + model + ".dae"), p, glm::vec3(0, yaw, 0), scale, "", true)));
	};
	for (float offset : {0.0f, -680.0f}) {
		glm::vec3 o(0, 0, offset);
		house("house_steps", glm::vec3(73, -2, -51) + o, 90, 10.5f * glm::vec3(1.35f, 1, 1));
		house("house_01", glm::vec3(70, 29.5f, 0) + o, -90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_frame", glm::vec3(71, 0, 74) + o, 90, glm::vec3(13));
		house(offset == 0 ? "house_01" : "house_room", glm::vec3(offset == 0 ? 70 : 86, offset == 0 ? 29.5f : -3, 153) + o, -90, offset == 0 ? glm::vec3(1, 1.4f, 1) * 26.0f : glm::vec3(13));
		house("house_01", glm::vec3(70, 29.5f, 221) + o, -90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_frame", glm::vec3(71, 0, 288) + o, 90, glm::vec3(13));
		house("house_01", glm::vec3(70, 29.5f, 356) + o, -90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_room", glm::vec3(86, -3, 418) + o, -90, glm::vec3(13));
		house("house_01", glm::vec3(69, 29.5f, 485) + o, -90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_frame", glm::vec3(71, 0, 549) + o, 90, glm::vec3(13));
		house("house_frame", glm::vec3(-71, 0, -37) + o, -90, glm::vec3(13));
		house("house_01", glm::vec3(-70, 29.5f, 30) + o, 90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_room", glm::vec3(-86, -3, 110) + o, 90, glm::vec3(13));
		house("house_01", glm::vec3(-70, 29.5f, 175) + o, 90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_steps", glm::vec3(-73, -2, 226) + o, -90, 10.5f * glm::vec3(1.5f, 1, 1));
		house("house_frame", glm::vec3(-71, 0, 292) + o, -90, glm::vec3(13));
		house("house_room", glm::vec3(-86, -3, 372) + o, 90, glm::vec3(13));
		house("house_01", glm::vec3(-70, 29.5f, 435) + o, 90, glm::vec3(1, 1.4f, 1) * 26.0f);
		house("house_frame", glm::vec3(-71, 0, 503.8f) + o, -90, glm::vec3(13));
		house("house_01", glm::vec3(-70, 29.5f, 568) + o, 90, glm::vec3(1, 1.4f, 1) * 26.0f);
	}
	// the south end of the street
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/wall/wall.dae"), glm::vec3(0, 0, -800), glm::vec3(0, 0, 90), glm::vec3(50, 100, 20), "", true)));
	// the pyramid, the goal, always in sight at the end of the street
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/pyramid/pyramid.dae"), glm::vec3(0, 195, 900), glm::vec3(0, 180, 0), glm::vec3(2.0f), "", true)));

	// street lamps with their red light
	const float lampZ[] = {29.95f, 188.76f, 325.656f, 456.175f, 598.802f, -650.0f, -491.0f, -354.0f, -224.0f, -81.0f};
	for (int i = 0; i < 10; i++) {
		float side = i % 2 == 0 ? 1.0f : -1.0f;
		float x = side * 62.0f;
		AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(x, 0, lampZ[i]), glm::vec3(-90, 0, side > 0 ? -90 : 90), glm::vec3(1), "", true)));
		AddLight(glm::vec3(x - side * 24.0f, 30, lampZ[i]), glm::vec3(1.0f, 0.42f, 0.2f), 180);
	}
}

void LevelState::BuildCourse() {
	using K = EnemyKind;

	// the start: a torii over the road, the first patrols
	AddTorii(glm::vec3(0, FLOOR_TOP, -640), 32, 36);
	encounters.push_back({-660, {{K::GRUNT, At(0, -560)}}, "hint_attack"});
	encounters.push_back({-560, {{K::GRUNT, At(-22, -470)}, {K::GRUNT, At(22, -480)}}, "hint_dodge"});

	// arena A: the patrol
	arenas.push_back({-440, -255, {{{K::GRUNT, At(-25, -360)}, {K::GRUNT, At(25, -360)}, {K::GRUNT, At(0, -330)}}, {{K::GRUNT, At(-30, -300)}, {K::GRUNT, At(30, -300)}, {K::SPITTER, At(0, -285)}}}, "objective_patrol"});
	for (float z : {-390.0f, -300.0f}) { // cover
		AddProp("crate", glm::vec3(-38, FLOOR_TOP + 5, z), glm::vec3(5), Config::LAYER_FLOOR);
		AddProp("crate", glm::vec3(36, FLOOR_TOP + 5, z + 22), glm::vec3(5), Config::LAYER_FLOOR);
	}
	AddShrine(glm::vec3(-42, FLOOR_TOP, -228));

	// the plasma trench, crossed on crates and moving platforms
	AddHazard(glm::vec3(0, FLOOR_TOP + 0.4f, -120), glm::vec3(50, 0.5f, 70));
	AddProp("crate", glm::vec3(-18, FLOOR_TOP + 4, -172), glm::vec3(7, 4, 7), Config::LAYER_FLOOR);
	AddBody(new MovingPlatform("crate", glm::vec3(-20, FLOOR_TOP + 7, -140), glm::vec3(22, FLOOR_TOP + 7, -140), glm::vec3(8, 1.5f, 8), 5.0f), Config::LAYER_FLOOR, -1);
	AddProp("crate", glm::vec3(22, FLOOR_TOP + 4, -108), glm::vec3(7, 4, 7), Config::LAYER_FLOOR);
	AddBody(new MovingPlatform("crate", glm::vec3(24, FLOOR_TOP + 7, -80), glm::vec3(-12, FLOOR_TOP + 7, -80), glm::vec3(8, 1.5f, 8), 4.5f, 0.5f), Config::LAYER_FLOOR, -1);
	AddGameObject(new HealingOrb(glm::vec3(22, FLOOR_TOP + 10, -108)));
	AddLight(glm::vec3(0, 12, -150), glm::vec3(1.0f, 0.15f, 0.7f), 110);
	AddLight(glm::vec3(0, 12, -85), glm::vec3(1.0f, 0.15f, 0.7f), 110);

	// a brute and his escort, in the open street
	encounters.push_back({10, {{K::BRUTE, At(0, 85)}, {K::GRUNT, At(-25, 110)}, {K::GRUNT, At(25, 110)}}, "hint_red"});
	AddShrine(glm::vec3(42, FLOOR_TOP, 170));

	// the barricade: crate stairs on the left, a lift on the right
	AddProp("stone_block", glm::vec3(0, FLOOR_TOP + 12, 262), glm::vec3(52, 12, 6), Config::LAYER_FLOOR);
	AddProp("crate", glm::vec3(-38, FLOOR_TOP + 3, 228), glm::vec3(6, 3, 6), Config::LAYER_FLOOR);
	AddProp("crate", glm::vec3(-38, FLOOR_TOP + 6, 241), glm::vec3(6, 6, 6), Config::LAYER_FLOOR);
	AddProp("crate", glm::vec3(-24, FLOOR_TOP + 9, 250), glm::vec3(6, 9, 6), Config::LAYER_FLOOR);
	AddBody(new MovingPlatform("crate", glm::vec3(36, FLOOR_TOP + 1.5f, 246), glm::vec3(36, FLOOR_TOP + 24.5f, 246), glm::vec3(7, 1.5f, 7), 6.0f), Config::LAYER_FLOOR, -1);
	AddDecoration("barrier", glm::vec3(0, FLOOR_TOP + 25.2f, 262), glm::vec3(50, 0.3f, 0.8f), glm::vec4(1, 0.2f, 0.1f, 0.4f), 4.0f); // glowing rim

	// arena B: the garrison
	arenas.push_back({320, 565, {{{K::GRUNT, At(-25, 420)}, {K::GRUNT, At(25, 420)}, {K::SPITTER, At(0, 470)}}, {{K::BRUTE, At(0, 430)}, {K::GRUNT, At(-30, 400)}, {K::GRUNT, At(30, 400)}}, {{K::BRUTE, At(-20, 450)}, {K::SPITTER, At(25, 500)}, {K::SPITTER, At(-25, 500)}, {K::GRUNT, At(0, 380)}}}, "objective_garrison"});
	for (float z : {380.0f, 480.0f}) {
		AddProp("crate", glm::vec3(-36, FLOOR_TOP + 5, z), glm::vec3(5), Config::LAYER_FLOOR);
		AddProp("crate", glm::vec3(-36, FLOOR_TOP + 14, z), glm::vec3(4), Config::LAYER_FLOOR);
		AddProp("crate", glm::vec3(38, FLOOR_TOP + 5, z + 40), glm::vec3(5), Config::LAYER_FLOOR);
	}
	AddShrine(glm::vec3(-42, FLOOR_TOP, 592));

	// the gate to the pyramid
	AddTorii(glm::vec3(0, FLOOR_TOP, gateZ), 34, 46);
	AddDecoration("barrier", glm::vec3(0, FLOOR_TOP + 22, gateZ + 3), glm::vec3(30, 22, 0.6f), glm::vec4(0.55f, 0.1f, 0.9f, 0.55f), 2.5f);
	AddLight(glm::vec3(0, 30, gateZ - 15), glm::vec3(0.7f, 0.2f, 1.0f), 160);

	for (size_t i = 0; i < arenas.size(); i++) {
		Arena& a = arenas[i];
		a.entry = new Barrier(glm::vec3(0, FLOOR_TOP + 16, a.startZ - 5), glm::vec3(50, 16, 1.5f));
		a.exit = new Barrier(glm::vec3(0, FLOOR_TOP + 16, a.endZ + 5), glm::vec3(50, 16, 1.5f));
		AddBody(a.entry, Config::LAYER_WALL, -1);
		AddBody(a.exit, Config::LAYER_WALL, -1);
	}
}

// ---------------------------------------------------------------- rules

int LevelState::AliveInGroup(int group) const {
	int n = 0;
	for (GameObject* go : gameObjects) {
		if (auto* e = go->As<Enemy>(); e && e->group == group && !e->IsDying() && !e->Remove()) {
			n++;
		}
	}
	return n;
}

void LevelState::UpdateEncounters() {
	const float z = player->GetWorldPosition().z();
	for (size_t i = 0; i < encounters.size(); i++) {
		Encounter& e = encounters[i];
		if (e.started || z < e.triggerZ) {
			continue;
		}
		e.started = true;
		for (const Spawn& s : e.spawns) {
			SpawnEnemy(s.kind, s.position)->group = (int)i;
		}
		if (!e.hint.empty()) {
			hud.ShowHint(e.hint, 6.0f);
		}
	}
}

void LevelState::UpdateArenas(float dt) {
	const float z = player->GetWorldPosition().z();
	for (size_t i = 0; i < arenas.size(); i++) {
		Arena& a = arenas[i];
		const int group = ARENA_GROUP + (int)i;
		if (a.cleared) {
			continue;
		}
		if (a.wave < 0) {
			if (z > a.startZ + 12 && z < a.endZ && !player->IsDead()) {
				// the trap closes
				a.entry->SetRaised(true);
				a.exit->SetRaised(true);
				a.wave = 0;
				a.waveDelay = 0.8f;
				activeArena = (int)i;
				hud.SetObjective(a.objective);
				ShakeCamera(0.3f, 0.6f);
			}
			continue;
		}
		int alive = AliveInGroup(group);
		int left = alive;
		for (size_t w = a.wave + (a.waveDelay > 0 ? 0 : 1); w < a.waves.size(); w++) {
			left += (int)a.waves[w].size();
		}
		hud.SetEnemiesLeft(left);
		if (a.waveDelay > 0) {
			a.waveDelay -= dt;
			if (a.waveDelay <= 0) {
				for (const Spawn& s : a.waves[a.wave]) {
					SpawnEnemy(s.kind, s.position)->group = group;
				}
			}
		} else if (alive == 0) {
			if (a.wave + 1 < (int)a.waves.size()) {
				a.wave++;
				a.waveDelay = 1.2f;
			} else {
				a.cleared = true;
				a.entry->SetRaised(false);
				a.exit->SetRaised(false);
				activeArena = -1;
				hud.SetEnemiesLeft(-1);
				hud.ShowBanner("banner_cleared", 2.2f);
				SpawnHealingOrb(Maths::BulletToGlm(player->GetWorldPosition()) + glm::vec3(0, 0, 25));
				objectiveStep = -1; // the next objective
			}
		}
	}
}

void LevelState::UpdateObjectives() {
	// the objective follows where the player is
	const float z = player->GetWorldPosition().z();
	int step = 0;
	const char* names[] = {"objective_streets", "objective_trench", "objective_barricade", "objective_pyramid"};
	if (z > -240) {
		step = 1;
	}
	if (z > 160) {
		step = 2;
	}
	if (z > 275) {
		step = 3;
	}
	if (activeArena >= 0) {
		return; // the arena's objective holds
	}
	if (step != objectiveStep) {
		objectiveStep = step;
		hud.SetObjective(names[step]);
	}
	if (!shownJumpHint && z > -215) {
		shownJumpHint = true;
		hud.ShowHint("hint_jump", 6.0f);
	}
	if (!shownPlungeHint && z > 200) {
		shownPlungeHint = true;
		hud.ShowHint("hint_plunge", 6.0f);
	}
}

void LevelState::UpdateGameplay(float dt) {
	UpdateShrines();
	if (!leaving) {
		UpdateEncounters();
		UpdateArenas(dt);
		UpdateObjectives();
	}
	UpdateMusic(dt);

	// dev: 1..7 jump to each part of the level
	if (Game::GetInstance()->IsDevMode()) {
		const float sections[] = {START_Z, -430, -225, -30, 175, 290, 600};
		for (int i = 0; i < 7; i++) {
			if (InputManager::GetInstance().KeyPress(SDLK_1 + i)) {
				player->Teleport(Maths::GlmToBullet(At(0, sections[i])));
			}
		}
		if (InputManager::GetInstance().KeyPress(SDLK_8)) { // onto the trench's first moving platform
			player->Teleport(btVector3(-20, 20, -140));
		}
	}
	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_o)) {
		for (GameObject* go : gameObjects) {
			if (auto* e = go->As<Enemy>(); e && !e->IsDying()) {
				e->ReceiveDamage(1000);
			}
		}
	}

	// through the torii: on to the pyramid
	glm::vec3 p = Maths::BulletToGlm(player->GetWorldPosition());
	if (!leaving && p.z > gateZ - 2 && std::abs(p.x) < 30 && !player->IsDead()) {
		leaving = true;
		leaveTimer = 0;
	}
	if (leaving) {
		leaveTimer += dt;
		stateFade = std::min(1.0f, leaveTimer / 1.0f);
		if (leaveTimer > 1.1f) {
			StopMusic();
			InputManager::GetInstance().ResetState();
			Game::GetInstance()->AddState([] { return new BossState(); });
		}
	}
}

void LevelState::RemoveEnemiesAndOrbs() {
	for (GameObject* go : gameObjects) {
		if (go->Is<Enemy>() || go->Is<Projectile>()) {
			go->RequestRemove();
		}
	}
}

void LevelState::OnPlayerRespawn() {
	// the fight that killed the player starts over
	RemoveEnemiesAndOrbs();
	for (Encounter& e : encounters) {
		if (e.started && AliveInGroup((int)(&e - &encounters[0])) > 0) {
			e.started = false;
		}
	}
	for (Arena& a : arenas) {
		if (!a.cleared && a.wave >= 0) {
			a.wave = -1;
			a.entry->SetRaised(false);
			a.exit->SetRaised(false);
		}
	}
	activeArena = -1;
	hud.SetEnemiesLeft(-1);
	objectiveStep = -1;
	Enemy::ResetAttackTurns();
}

// ---------------------------------------------------------------- music

float LevelState::DistanceToNextFight() const {
	const float z = player->GetWorldPosition().z();
	float best = 1e9f;
	for (const Encounter& e : encounters) {
		if (!e.started && e.triggerZ > z) {
			best = std::min(best, e.triggerZ - z);
		}
	}
	for (const Arena& a : arenas) {
		if (!a.cleared && a.startZ > z) {
			best = std::min(best, a.startZ - z);
		}
	}
	return best;
}

void LevelState::UpdateMusic(float dt) {
	if (!musicStarted) {
		// every layer plays from the start, in sync; the mix only changes their volume
		musicStarted = true;
		street->SetGain(1);
		street->Play();
		for (auto& b : buildups) {
			b->SetGain(0);
			b->Play();
		}
		for (auto& t : taikos) {
			t->SetGain(0);
			t->Play();
		}
		combat->SetGain(0);
		combat->Play();
	}
	street->Update(dt);
	combat->Update(dt);
	combatEnd->Update(dt);
	for (auto& b : buildups) {
		b->Update(dt);
	}
	for (auto& t : taikos) {
		t->Update(dt);
	}
	float previousClock = barClock;
	barClock += dt;
	const bool newBar = std::fmod(barClock, BAR) < std::fmod(previousClock, BAR);

	// how much danger is around
	int nearby = 0;
	glm::vec3 p = Maths::BulletToGlm(player->GetWorldPosition());
	for (GameObject* go : gameObjects) {
		if (auto* e = go->As<Enemy>(); e && !e->IsDying()) {
			if (glm::length(Maths::BulletToGlm(e->GetWorldPosition()) - p) < 140.0f || e->group >= ARENA_GROUP) {
				nearby++;
			}
		}
	}
	const float next = DistanceToNextFight();
	Mood want = nearby > 0 || activeArena >= 0 ? Mood::COMBAT : next < 260.0f ? Mood::TENSION
																			  : Mood::EXPLORE;

	if (want != Mood::COMBAT && mood == Mood::COMBAT) {
		// the fight ended: the closing hit, the street comes back
		combatEnd->SetGain(1);
		combatEnd->Play();
		combat->FadeOut(1.5f);
		if (taiko >= 0) {
			taikos[taiko]->FadeOut(1.0f);
		}
		taiko = -1;
		street->FadeIn(1, 3);
	}
	if (want == Mood::COMBAT && mood != Mood::COMBAT) {
		street->FadeOut(1.0f);
		for (auto& b : buildups) {
			b->FadeOut(0.8f);
		}
		combat->FadeIn(1, 0.8f);
	}
	mood = want;

	if (mood == Mood::TENSION) {
		// one buildup layer by distance, the street fading under it
		float k = glm::clamp(1.0f - (next - 40.0f) / 220.0f, 0.0f, 1.0f);
		street->SetGain(1.0f - 0.7f * k);
		int layer = std::min(5, (int)(k * 6));
		for (int i = 0; i < 6; i++) {
			buildups[i]->SetGain(i == layer ? 0.9f : 0.0f);
		}
	} else if (mood == Mood::EXPLORE) {
		for (auto& b : buildups) {
			b->SetGain(0);
		}
	} else {
		// battle drums: more enemies, heavier layer (changing on a bar)
		int want = glm::clamp(nearby - 1, 0, 4);
		if (taiko < 0 || (want != taiko && newBar)) {
			if (taiko >= 0) {
				taikos[taiko]->FadeOut(0.5f);
			}
			taikos[want]->FadeIn(1, 0.5f);
			taiko = want;
		}
	}
}

void LevelState::StopMusic() {
	street->Stop();
	combat->Stop();
	combatEnd->Stop();
	for (auto& b : buildups) {
		b->Stop();
	}
	for (auto& t : taikos) {
		t->Stop();
	}
}
