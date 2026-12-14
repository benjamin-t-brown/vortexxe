#include "Render.h"
#include "game/state.h"
#include "game/utils/StructGauge.hpp"
#include "lib/sdl2w/L10n.h"
#include "lib/sdl2w/Window.h"
#include <algorithm>
#include <sstream>

namespace program {

Render::Render(sdl2w::Window& windowA) : window(windowA), ui(windowA) {}

void Render::setup() {
  ui.setup();
  auto& store = window.getStore();
  for (int i = 0; i < 4; i++) {
    starSprites[i] = &store.getSprite("stars_" + std::to_string(i));
  }
  int tileWidth = WINDOW_WIDTH / 32;
  int tileHeight = WINDOW_HEIGHT / 32;
  background.clear();
  for (int i = 0; i < tileHeight; i++) {
    for (int j = 0; j < tileWidth; j++) {
      background.push_back((rand()) % 4);
    }
  }
}

void Render::renderUi(const State& state) {
  auto& draw = window.getDraw();
  if (state.inputState == InputState::PRE_LEVEL) {
    draw.drawText(std::string(TRANSLATE("Press to start")),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = WINDOW_WIDTH / 2,
                   .y = WINDOW_HEIGHT / 2 - 64,
                   .color = {255, 255, 255, 255},
                   .centered = true});
  }

  if (state.inputState == InputState::POST_LEVEL_WAITING_FOR_END_TRANSITION) {
    draw.drawText(std::string(TRANSLATE("Level completed")),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = WINDOW_WIDTH / 2,
                   .y = WINDOW_HEIGHT / 2,
                   .color = {0, 255, 0, 255},
                   .centered = true});
  }

  if (state.inputState == InputState::POST_LEVEL_WAITING_FOR_SCORE_TO_SHOW ||
      state.inputState == InputState::POST_LEVEL) {
    ui.drawPostLevelUi(state);
  }

  if (state.inputState == InputState::GAME_OVER) {
    ui.drawGameOverUi();
  }

  if (state.inputState == InputState::MENU) {
    ui.drawMenuUi(state);
  }

  if (!structGaugeIsEmpty(state.fadeGauge)) {
    Uint8 alpha = static_cast<Uint8>(255. * structGaugeGetPct(state.fadeGauge));
    draw.drawRect(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, {0, 0, 0, alpha});
  }

  if (state.inputState == InputState::LEVEL ||
      state.inputState == InputState::POST_LEVEL_WAITING_FOR_SCORE_TO_SHOW ||
      state.inputState == InputState::POST_LEVEL_WAITING_FOR_END_TRANSITION ||
      state.inputState == InputState::PRE_LEVEL ||
      state.inputState == InputState::DEFEATED) {
    ui.drawLevelUi(state);
  }
}

int Render::headingToShipSpriteIndex(double heading) const {
  double intHeading = static_cast<int>(heading);
  while (intHeading < 0) {
    intHeading += 360;
  }
  while (intHeading >= 360) {
    intHeading -= 360;
  }

  const int numSprites = 40;
  return (intHeading / 360) * numSprites;
}

void Render::renderAsteroid(Asteroid& asteroid) {
  asteroid.anim->update(std::min(window.getDeltaTime(), 100));
  window.getDraw().drawAnimation(
      *asteroid.anim,
      sdl2w::RenderableParams{
          .scale = {1., 1.},
          .x = static_cast<int>(asteroid.physics.x),
          .y = static_cast<int>(asteroid.physics.y),
          .centered = true});
}

void Render::renderSaucer(Saucer& saucer) {
  saucer.anim->update(std::min(window.getDeltaTime(), 100));
  window.getDraw().drawAnimation(
      *saucer.anim,
      sdl2w::RenderableParams{
          .scale = {1., 1.},
          .x = static_cast<int>(saucer.physics.x),
          .y = static_cast<int>(saucer.physics.y),
          .centered = true});
}

void Render::renderHomingMine(HomingMine& homingMine) {
  homingMine.anim->update(std::min(window.getDeltaTime(), 100));
  window.getDraw().drawAnimation(
      *homingMine.anim,
      sdl2w::RenderableParams{
          .scale = {1., 1.},
          .x = static_cast<int>(homingMine.physics.x),
          .y = static_cast<int>(homingMine.physics.y),
          .centered = true});
}

void Render::renderBullet(Bullet& bullet) {
  bullet.anim->update(std::min(window.getDeltaTime(), 100));
  window.getDraw().drawAnimation(
      *bullet.anim,
      sdl2w::RenderableParams{
          .scale = {1., 1.},
          .x = static_cast<int>(bullet.physics.x),
          .y = static_cast<int>(bullet.physics.y),
          .centered = true});
}

void Render::renderPowerup(Powerup& powerup) {
  powerup.anim->update(std::min(window.getDeltaTime(), 100));
  window.getDraw().drawAnimation(
      *powerup.anim,
      sdl2w::RenderableParams{
          .scale = {1., 1.},
          .x = static_cast<int>(powerup.physics.x),
          .y = static_cast<int>(powerup.physics.y),
          .centered = true});
}

void Render::renderShip(Ship& ship) {
  std::stringstream ss;

  if (!ship.isDestroyed) {
    ss << "ship";
    if (ship.armorCount > 0) {
      ss << "_armor";
    }
    ss << "_" << headingToShipSpriteIndex(ship.heading.angle + 5);

    auto& draw = window.getDraw();
    draw.drawSprite(window.getStore().getSprite(ss.str()),
                    sdl2w::RenderableParams{
                        .scale = {1., 1.},
                        .x = static_cast<int>(ship.physics.x),
                        .y = static_cast<int>(ship.physics.y),
                        .centered = true});
    if (ship.isShielded) {
      ship.shieldAnim.update(std::min(window.getDeltaTime(), 100));
      draw.drawAnimation(ship.shieldAnim,
                         sdl2w::RenderableParams{
                             .scale = {1., 1.},
                             .x = static_cast<int>(ship.physics.x),
                             .y = static_cast<int>(ship.physics.y),
                             .centered = true});
    }
  }
}

void Render::renderAnimatedParticle(AnimatedParticle& particle) {
  auto& draw = window.getDraw();
  if (particle.text.size()) {
    draw.drawText(particle.text,
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = static_cast<int>(particle.physics.x),
                   .y = static_cast<int>(particle.physics.y),
                   .color = particle.color,
                   .centered = true});
  } else {
    particle.anim->update(std::min(window.getDeltaTime(), 100));
    draw.drawAnimation(*particle.anim,
                       sdl2w::RenderableParams{
                           .scale = {1., 1.},
                           .x = static_cast<int>(particle.physics.x),
                           .y = static_cast<int>(particle.physics.y),
                           .centered = true});
  }
}

void Render::renderStars() {
  int tileWidth = WINDOW_WIDTH / 32;
  int tileHeight = WINDOW_HEIGHT / 32;
  auto& draw = window.getDraw();
  for (int i = 0; i < tileHeight; i++) {
    for (int j = 0; j < tileWidth; j++) {
      unsigned int ind = background[i * tileWidth + j];
      draw.drawSprite(*starSprites[ind],
                      sdl2w::RenderableParams{
                          .scale = {1., 1.},
                          .x = j * 32 + 16,
                          .y = i * 32 + 16,
                          .centered = true});
    }
  }
}

} // namespace program
