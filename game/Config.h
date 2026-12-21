/*
 * Config.h
 *
 * Game-wide settings: collision layers.
 */

#ifndef GAME_CONFIG_H_
#define GAME_CONFIG_H_

namespace Config {

constexpr int LAYER_NONE = 0;
constexpr int LAYER_PLAYER = 1 << 1;
constexpr int LAYER_ENEMY = 1 << 2;
constexpr int LAYER_WALL = 1 << 3;
constexpr int LAYER_FLOOR = 1 << 4;
constexpr int LAYER_ENEMY_ATTACK = 1 << 5; // enemies' attack boxes
constexpr int LAYER_PLAYER_ATTACK = 1 << 6; // the player's sword box
constexpr int LAYER_BOSS = 1 << 7;

} // namespace Config

#endif /* GAME_CONFIG_H_ */
