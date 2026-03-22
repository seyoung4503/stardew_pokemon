/*
 * main.c — stub entry point.
 * The real main() lives in platform/platform_macos.m
 * because macOS requires NSApplication setup in Objective-C.
 * This file exists so the project has a main.c for clarity.
 *
 * The platform layer calls:
 *   game_init()
 *   game_update()  (60Hz)
 *   game_render()  (60Hz)
 *   game_shutdown()
 *
 * See game.c for the game logic entry points.
 */
