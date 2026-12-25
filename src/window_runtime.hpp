#pragma once
#include <SDL.h>
#include <algorithm>
#include <cmath>
#include <string>
#include "gameplay.hpp"

namespace cote {
inline int ScreenX(float x) { return 640 + static_cast<int>(x * 25.0f); }
inline int ScreenY(float y) { return 360 - static_cast<int>(y * 25.0f); }
inline void Fill(SDL_Renderer* r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue) {
  SDL_SetRenderDrawColor(r, red, green, blue, 255);
  SDL_Rect rect{x, y, w, h};
  SDL_RenderFillRect(r, &rect);
}
inline void Circle(SDL_Renderer* r, int cx, int cy, int radius, Uint8 red, Uint8 green, Uint8 blue) {
  SDL_SetRenderDrawColor(r, red, green, blue, 255);
  for (int y = -radius; y <= radius; ++y) {
    const int half = static_cast<int>(std::sqrt(static_cast<float>(radius * radius - y * y)));
    SDL_RenderDrawLine(r, cx - half, cy + y, cx + half, cy + y);
  }
}
inline void DrawBar(SDL_Renderer* r, int x, int y, int width, float value, Uint8 red, Uint8 green, Uint8 blue) {
  Fill(r, x, y, width, 12, 22, 34, 49);
  Fill(r, x + 2, y + 2, static_cast<int>((width - 4) * std::clamp(value / 100.0f, 0.0f, 1.0f)), 8, red, green, blue);
}
inline void DrawWindowFrame(SDL_Renderer* r, const Game& game, int frame) {
  SDL_SetRenderDrawColor(r, 5, 12, 28, 255);
  SDL_RenderClear(r);
  // Diagonal alien battlefield and subtle grid.
  for (int x = 40; x < 1240; x += 50) {
    SDL_SetRenderDrawColor(r, 18, 38, 55, 255);
    SDL_RenderDrawLine(r, x, 40, x, 680);
  }
  for (int y = 40; y < 680; y += 50) {
    SDL_SetRenderDrawColor(r, 18, 38, 55, 255);
    SDL_RenderDrawLine(r, 40, y, 1240, y);
  }
  Fill(r, 60, 55, 1160, 610, 12, 26, 40);
  // Reapply the tactical grid above the field.
  SDL_SetRenderDrawColor(r, 23, 48, 64, 255);
  for (int x = 60; x < 1200; x += 50) SDL_RenderDrawLine(r, x, 55, x, 665);
  for (int y = 55; y < 665; y += 50) SDL_RenderDrawLine(r, 60, y, 1200, y);
  // Fortress and defensive platforms.
  Fill(r, ScreenX(8) - 78, ScreenY(8) - 78, 156, 156, 58, 28, 67);
  Fill(r, ScreenX(8) - 45, ScreenY(8) - 45, 90, 90, 112, 38, 74);
  Circle(r, ScreenX(8), ScreenY(8), 20, game.CoreVulnerable() ? 255 : 92, 48, 100);
  for (const auto& defense : game.defenses) if (defense.alive) {
    Fill(r, ScreenX(defense.p.x) - 19, ScreenY(defense.p.y) - 19, 38, 38, 173, 48, 65);
    Circle(r, ScreenX(defense.p.x), ScreenY(defense.p.y), 8, 255, 128, 72);
  }
  // Hostile units.
  for (const auto& enemy : game.drones) if (enemy.alive) {
    const int radius = enemy.kind == EnemyKind::Elite ? 17 : 12;
    Circle(r, ScreenX(enemy.p.x), ScreenY(enemy.p.y), radius, 244, 112, 48);
    Circle(r, ScreenX(enemy.p.x), ScreenY(enemy.p.y), 4, 255, 220, 150);
  }
  // Player bolts and incoming fire.
  for (const auto& shot : game.shots)
    Circle(r, ScreenX(shot.p.x), ScreenY(shot.p.y), shot.charged ? 8 : 4,
           shot.charged ? 60 : 255, shot.charged ? 220 : 218, shot.charged ? 255 : 96);
  for (const auto& shot : game.enemyShots)
    Circle(r, ScreenX(shot.p.x), ScreenY(shot.p.y), 5, 255, 55, 58);
  // Player ship: animated wings and blinking damage feedback.
  const int px = ScreenX(game.player.x), py = ScreenY(game.player.y);
  const int flap = static_cast<int>(std::sin(frame * 0.22f) * 7.0f);
  const bool visible = game.invulnerable == 0 || (frame / 5) % 2 == 0;
  if (visible) {
    SDL_SetRenderDrawColor(r, 68, 245, 190, 255);
    SDL_RenderDrawLine(r, px - 24, py + 15 + flap, px, py - 20);
    SDL_RenderDrawLine(r, px, py - 20, px + 24, py + 15 - flap);
    SDL_RenderDrawLine(r, px - 24, py + 15 + flap, px + 24, py + 15 - flap);
    SDL_RenderDrawLine(r, px - 24, py + 15 + flap, px, py + 7);
    SDL_RenderDrawLine(r, px + 24, py + 15 - flap, px, py + 7);
    Circle(r, px, py, 7, 110, 255, 210);
  }
  // Screen-space instrumentation.
  DrawBar(r, 82, 78, 220, game.playerHp, 52, 226, 157);
  DrawBar(r, 82, 98, 220, game.energy, 55, 166, 255);
  DrawBar(r, 998, 78, 220, game.coreHp, 244, 70, 118);
  SDL_SetRenderDrawColor(r, 185, 220, 232, 255);
  SDL_RenderDrawLine(r, 82, 126, 302, 126);
  for (int i = 0; i < game.lives; ++i) Circle(r, 96 + i * 22, 145, 6, 90, 245, 190);
  SDL_RenderPresent(r);
}
inline int RunWindow(Game& game) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
    SDL_Log("SDL initialization failed: %s", SDL_GetError());
    return 2;
  }
  SDL_Window* window = SDL_CreateWindow("COTE // MISSION 1-1: THE ALIEN FORTRESS",
      SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);
  if (!window) { SDL_Log("Window creation failed: %s", SDL_GetError()); SDL_Quit(); return 2; }
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  if (!renderer) { SDL_Log("Renderer creation failed: %s", SDL_GetError()); SDL_DestroyWindow(window); SDL_Quit(); return 2; }
  SDL_GameController* controller = nullptr;
  for (int i = 0; i < SDL_NumJoysticks(); ++i) if (SDL_IsGameController(i)) { controller = SDL_GameControllerOpen(i); if (controller) break; }
  bool running = true;
  bool paused = false;
  int frame = 0;
  Uint64 previous = SDL_GetPerformanceCounter();
  double accumulator = 0.0;
  const double step = 1.0 / 60.0;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) running = false;
      if (event.type == SDL_KEYDOWN && !event.key.repeat) {
        switch (event.key.keysym.sym) {
          case SDLK_ESCAPE: running = false; break;
          case SDLK_p: paused = !paused; game.paused = paused; break;
          case SDLK_r: game.Restart(); game.paused = paused; break;
          default: break;
        }
      }
      if (event.type == SDL_CONTROLLERBUTTONDOWN) {
        if (event.cbutton.button == SDL_CONTROLLER_BUTTON_START) { paused = !paused; game.paused = paused; }
        if (event.cbutton.button == SDL_CONTROLLER_BUTTON_BACK) { game.Restart(); game.paused = paused; }
      }
    }
    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    float dx = (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT] ? 1.0f : 0.0f) -
               (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT] ? 1.0f : 0.0f);
    float dy = (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP] ? 1.0f : 0.0f) -
               (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN] ? 1.0f : 0.0f);
    bool fire = keys[SDL_SCANCODE_SPACE] || keys[SDL_SCANCODE_F];
    bool charge = keys[SDL_SCANCODE_C] != 0;
    if (controller) {
      const Sint16 ax = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX);
      const Sint16 ay = SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY);
      if (std::abs(ax) > 7000) dx = static_cast<float>(ax) / 32767.0f;
      if (std::abs(ay) > 7000) dy = -static_cast<float>(ay) / 32767.0f;
      fire = fire || SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_A);
      charge = charge || SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_X);
    }
    const Uint64 now = SDL_GetPerformanceCounter();
    accumulator += static_cast<double>(now - previous) / static_cast<double>(SDL_GetPerformanceFrequency());
    previous = now;
    accumulator = std::min(accumulator, 0.20);
    while (accumulator >= step) {
      if (!paused && game.state == State::Playing) game.Step(dx, dy, fire, charge);
      accumulator -= step;
    }
    DrawWindowFrame(renderer, game, frame++);
    if (game.state == State::Won) SDL_SetWindowTitle(window, "COTE // FORTRESS DESTROYED — VICTORY");
    else if (game.state == State::Lost) SDL_SetWindowTitle(window, "COTE // SHIP LOST — GAME OVER (R TO RESTART)");
    else if (paused) SDL_SetWindowTitle(window, "COTE // PAUSED — P TO RESUME");
    else SDL_SetWindowTitle(window, "COTE // MISSION 1-1 — WASD/ARROWS MOVE | SPACE FIRE | C CHARGE | P PAUSE | R RESTART | ESC QUIT");
    if (!SDL_RENDERER_PRESENTVSYNC) SDL_Delay(1);
  }
  if (controller) SDL_GameControllerClose(controller);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
}
