#pragma once
#include "raylib.h"
#include <string>

// ─── Window ────────────────────────────────────────────────────────────────────
inline constexpr int SCREEN_WIDTH  = 1920;
inline constexpr int SCREEN_HEIGHT = 1080;
inline constexpr int TARGET_FPS    = 60;
inline constexpr std::string_view WINDOW_TITLE = "SMS Drone Show";

// ─── Asset base paths ──────────────────────────────────────────────────────────
inline constexpr std::string_view ASSETS     = "assets/";
inline constexpr std::string_view IMG        = "assets/images/";
inline constexpr std::string_view ANIM       = "assets/images/animations/";
inline constexpr std::string_view SFX        = "assets/audio/sfx/";
inline constexpr std::string_view MUSIC      = "assets/audio/music/";
inline constexpr std::string_view FONTS_DIR  = "assets/fonts/";
inline constexpr std::string_view MODELS_DIR = "assets/models/";

// ─── Physics / movement ───────────────────────────────────────────────────────
inline constexpr float PLAYER_SPEED = 200.0f;
inline constexpr float GRAVITY      = 900.0f;
inline constexpr float JUMP_FORCE   = -450.0f;

// ─── Colors ───────────────────────────────────────────────────────────────────
inline constexpr Color BG_COLOR     = { 20, 20, 30, 255 };
inline constexpr Color TEXT_COLOR  = RAYWHITE;

// ─── Font Spec ───────────────────────────────────────────────────────────────────
inline constexpr float FONT_SMALL = 32.0f;
inline constexpr float FONT_MEDIUM = 64.0f;
inline constexpr float FONT_LARGE = 128.0f;

inline constexpr float SPACING = 10.0f;    // spacing between characters