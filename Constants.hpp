#pragma once
#include <string>

// ─── Window ───────────────────────────────────────────────
const int         WINDOW_WIDTH  = 1200;
const int         WINDOW_HEIGHT = 500;
const int         FPS           = 60;
const std::string GAME_TITLE    = "BunkerRun";

// ─── Ground ───────────────────────────────────────────────
const float GROUND_Y      = 380.f;   // top of the ground surface
const float GROUND_HEIGHT = 120.f;   // visual strip below GROUND_Y

// ─── Player ───────────────────────────────────────────────
const float PLAYER_START_X     = 150.f;
const float JUMP_VELOCITY      = -16.f;
const float GRAVITY            = 0.65f;
const float INVINCIBILITY_TIME = 2.0f;   // seconds after a hit

// Player dimensions
const float PLAYER_W        = 40.f;
const float PLAYER_H        = 70.f;
const float PLAYER_DUCK_H   = 35.f;   // height while ducking

// ─── Obstacles ────────────────────────────────────────────
const float OBS_SPEED_MIN       = 4.5f;
const float OBS_SPEED_MAX       = 8.0f;
const float SPAWN_INTERVAL_MIN  = 1.0f;   // seconds between spawns
const float SPAWN_INTERVAL_MAX  = 2.5f;

// ─── Game ─────────────────────────────────────────────────
const float GAME_DURATION    = 60.f;    // seconds to reach the bunker
const float TOTAL_DISTANCE   = 5000.f;  // scroll units for progress bar

// ─── Enumerations ─────────────────────────────────────────
enum class PlayerState { RUNNING, JUMPING, DUCKING, HURT, DEAD };

enum class ObstacleType {
    MINE,        // ground – wide & flat
    STONE,       // ground – tall block
    BARBED_WIRE, // ground – ducking required
    DRONE,       // aerial – mid height
    BIRD,        // aerial – high
    EXPLOSION    // ground – flashing hazard
};

enum class GameState { MENU, ABOUT, PLAYING, PAUSED, GAME_OVER, WIN };
