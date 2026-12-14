#include "Ui.h"
#include "LibHTML.h"
#include "game/state.h"
#include "game/utils/StructGauge.hpp"
#include "lib/sdl2w/L10n.h"
#include "lib/sdl2w/Window.h"

namespace program {

namespace ui {
Ui::Ui(sdl2w::Window& window) : window(window) {}

void Ui::setup() {
  ProgressProps shieldBarProps = {
      .layout{.x = 300, .y = 5, .width = 50, .height = 12},
      .bgColor{255, 255, 255, 255},
      .fgColor{57, 120, 168, 255},
  };
  shieldBar.setProps(window, shieldBarProps);

  shieldText = std::string(TRANSLATE("Shield"));
  auto textSz = window.getDraw().measureText(
      shieldText,
      {.fontName = "default", .fontSize = sdl2w::TEXT_SIZE_18});

  scoreTextLayout = {.x = 2, .y = 0};
  bonusTextLayout = {.x = 125, .y = 0};
  shieldBarTextLayout = {.x = shieldBarProps.layout.x - textSz.first - 5, .y = 0};

  livesTextLayout = {.x = 365, .y = 0};
  levelTextLayout = {.x = 440, .y = 0};

  menuTitleTextLayout = {.x = WINDOW_WIDTH / 2 - 22, .y = WINDOW_HEIGHT / 2 - 100};
  menuSubtitleTextLayout = {.x = WINDOW_WIDTH / 2 + 84 - 22, .y = WINDOW_HEIGHT / 2 - 88};
  menuLastScoreTextLayout = {.x = WINDOW_WIDTH / 2, .y = WINDOW_HEIGHT / 2 + 100};
  menuInstructionsShootTheseLayout = {.x = WINDOW_WIDTH / 2,
                                      .y = WINDOW_HEIGHT / 2 - 150 + 40};
  menuInstructionsDontShootTheseLayout = {.x = WINDOW_WIDTH / 2, .y = WINDOW_HEIGHT / 2 + 40};

  auto& store = window.getStore();
  shootThese.clear();
  shootThese.reserve(3);
  shootThese.push_back(store.createAnimation("bonus0"));
  shootThese.push_back(store.createAnimation("star"));
  shootThese.push_back(store.createAnimation("shooting_star"));
  for (auto& a : shootThese) {
    a.start();
  }

  dontShootThese.clear();
  dontShootThese.reserve(3);
  dontShootThese.push_back(store.createAnimation("heart"));
  dontShootThese.push_back(store.createAnimation("candy"));
  dontShootThese.push_back(store.createAnimation("capsule"));
  for (auto& a : dontShootThese) {
    a.start();
  }
}

void Ui::drawLevelUi(const State& state) {
  auto& draw = window.getDraw();

  draw.drawRect(0, 0, WINDOW_WIDTH, 22, {107, 37, 37, 255});

  draw.drawText(std::string(TRANSLATE("Score")) + " " + std::to_string(state.score),
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = scoreTextLayout.x,
                 .y = scoreTextLayout.y,
                 .color = {255, 255, 255, 255}});

  draw.drawText(std::string(TRANSLATE("Bonus")) + " " + std::to_string(state.bonus),
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = bonusTextLayout.x,
                 .y = bonusTextLayout.y,
                 .color = {255, 255, 255, 255}});

  draw.drawText(shieldText,
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = shieldBarTextLayout.x,
                 .y = shieldBarTextLayout.y,
                 .color = {255, 255, 255, 255}});

  shieldBar.pct = 1. - structGaugeGetPct(state.ship.shieldGauge);
  shieldBar.draw(window);

  draw.drawText(std::string(TRANSLATE("Lives")) + " " + std::to_string(state.lives),
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = livesTextLayout.x,
                 .y = livesTextLayout.y,
                 .color = {255, 255, 255, 255}});

  draw.drawText(std::string(TRANSLATE("Level")) + " " + std::to_string(state.level),
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = levelTextLayout.x,
                 .y = levelTextLayout.y,
                 .color = {255, 255, 255, 255}});

  int gunInfoYOffset = 0;
  const int gunInfoY = 22;

  const std::string bigGunLabel(TRANSLATE("Big"));
  const std::string rapidGunLabel(TRANSLATE("Rapid"));
  const std::string spreadGunLabel(TRANSLATE("Spread"));

  if (state.ship.numBigShots > 0) {
    draw.drawText(bigGunLabel + ": " + std::to_string(state.ship.numBigShots),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = 2,
                   .y = gunInfoY + gunInfoYOffset,
                   .color = state.ship.selectedGun == SELECTED_GUN_LARGE
                                ? SDL_Color{255, 0, 0, 255}
                                : SDL_Color{255, 255, 255, 255}});
    gunInfoYOffset += 16;
  }
  if (state.ship.numRapidShots > 0) {
    draw.drawText(rapidGunLabel + ": " + std::to_string(state.ship.numRapidShots),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = 2,
                   .y = gunInfoY + gunInfoYOffset,
                   .color = state.ship.selectedGun == SELECTED_GUN_RAPID
                                ? SDL_Color{255, 0, 0, 255}
                                : SDL_Color{255, 255, 255, 255}});
    gunInfoYOffset += 16;
  }
  if (state.ship.numSpreadShots > 0) {
    draw.drawText(spreadGunLabel + ": " + std::to_string(state.ship.numSpreadShots),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = 2,
                   .y = gunInfoY + gunInfoYOffset,
                   .color = state.ship.selectedGun == SELECTED_GUN_SPREAD
                                ? SDL_Color{255, 0, 0, 255}
                                : SDL_Color{255, 255, 255, 255}});
    gunInfoYOffset += 16;
  }

  if (state.bonusMult > 1) {
    draw.drawText("x" + std::to_string(state.bonusMult),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = bonusTextLayout.x,
                   .y = bonusTextLayout.y + 22,
                   .color = {255, 255, 255, 255}});
  }
}

void Ui::drawPostLevelUi(const State& state) {
  auto& draw = window.getDraw();
  draw.drawText(std::string(TRANSLATE("Score")) + " " + std::to_string(state.score),
                {.fontName = "default",
                 .fontSize = sdl2w::TEXT_SIZE_18,
                 .x = WINDOW_WIDTH / 2,
                 .y = WINDOW_HEIGHT / 2,
                 .color = {255, 255, 255, 255},
                 .centered = true});

  draw.drawText(
      std::string(TRANSLATE("Bonus")) + " " + std::to_string(state.bonus) +
          (state.bonusMult > 1 ? " x " + std::to_string(state.bonusMult) : ""),
      {.fontName = "default",
       .fontSize = sdl2w::TEXT_SIZE_18,
       .x = WINDOW_WIDTH / 2,
       .y = WINDOW_HEIGHT / 2 - 32,
       .color = state.bonus > 0 ? SDL_Color{95, 95, 255, 255}
                                : SDL_Color{255, 255, 255, 255},
       .centered = true});
}

void Ui::drawGameOverUi() {
  window.getDraw().drawText(std::string(TRANSLATE("Game Over")),
                            {.fontName = "default",
                             .fontSize = sdl2w::TEXT_SIZE_18,
                             .x = WINDOW_WIDTH / 2,
                             .y = WINDOW_HEIGHT / 2,
                             .color = {255, 0, 0, 255},
                             .centered = true});
}

void Ui::drawMenuUi(const State& state) {
  auto& draw = window.getDraw();
  const int dt = std::min(window.getDeltaTime(), 100);
  if (state.menuInd == 0) {
    draw.drawText("VORTEX",
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_48,
                   .x = menuTitleTextLayout.x - 2,
                   .y = menuTitleTextLayout.y - 2,
                   .color = {100, 100, 100, 255},
                   .centered = true});
    draw.drawText("VORTEX",
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_48,
                   .x = menuTitleTextLayout.x,
                   .y = menuTitleTextLayout.y,
                   .color = {255, 255, 255, 255},
                   .centered = true});
    draw.drawText("XE",
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_36,
                   .x = menuSubtitleTextLayout.x - 2,
                   .y = menuSubtitleTextLayout.y - 2,
                   .color = {100, 100, 100, 255},
                   .centered = true});
    draw.drawText("XE",
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_36,
                   .x = menuSubtitleTextLayout.x,
                   .y = menuSubtitleTextLayout.y,
                   .color = {255, 255, 0, 255},
                   .centered = true});

    draw.drawText(std::string(TRANSLATE("Last Score")) + " " +
                      std::to_string(state.lastScore),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = menuLastScoreTextLayout.x,
                   .y = menuLastScoreTextLayout.y,
                   .color = {255, 255, 255, 255},
                   .centered = true});
    draw.drawText(std::string(TRANSLATE("High Score")) + " " +
                      std::to_string(state.highScore),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_18,
                   .x = menuLastScoreTextLayout.x,
                   .y = menuLastScoreTextLayout.y + 36,
                   .color = {255, 255, 255, 255},
                   .centered = true});
  } else if (state.menuInd == 1) {
    const int lineHeight = 64;
    const int startingX = WINDOW_WIDTH / 2 - lineHeight;

    draw.drawText(std::string(TRANSLATE("Shoot These")),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_24,
                   .x = menuInstructionsShootTheseLayout.x,
                   .y = menuInstructionsShootTheseLayout.y,
                   .color = {255, 255, 255, 255},
                   .centered = true});

    for (int i = 0; i < static_cast<int>(shootThese.size()); i++) {
      int yOffset = 0;
      if (i == 2) {
        yOffset = -16;
      }
      shootThese[i].update(dt);
      draw.drawAnimation(shootThese[i],
                         sdl2w::RenderableParams{
                             .scale = {1., 1.},
                             .x = startingX + i * lineHeight,
                             .y = menuInstructionsShootTheseLayout.y + lineHeight + yOffset,
                             .centered = true});
    }

    draw.drawText(std::string(TRANSLATE("Capture These (Don't Shoot)")),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_24,
                   .x = menuInstructionsDontShootTheseLayout.x,
                   .y = menuInstructionsDontShootTheseLayout.y,
                   .color = {255, 255, 255, 255},
                   .centered = true});

    for (int i = 0; i < static_cast<int>(dontShootThese.size()); i++) {
      dontShootThese[i].update(dt);
      draw.drawAnimation(dontShootThese[i],
                         sdl2w::RenderableParams{
                             .scale = {1., 1.},
                             .x = startingX + i * lineHeight,
                             .y = menuInstructionsDontShootTheseLayout.y + lineHeight,
                             .centered = true});
    }
  } else if (state.menuInd == 2) {
    const auto& controls = libhtml::getControlHints();
    const int titleY = WINDOW_HEIGHT / 2 - 125;
    const int startY = WINDOW_HEIGHT / 2 - 68;
    const int rowStep = 38;
    const int labelX = WINDOW_WIDTH / 2 - 205;
    const int valueX = WINDOW_WIDTH / 2 - 20;

    draw.drawText(std::string(TRANSLATE("Controls")),
                  {.fontName = "default",
                   .fontSize = sdl2w::TEXT_SIZE_24,
                   .x = WINDOW_WIDTH / 2,
                   .y = titleY,
                   .color = {255, 255, 0, 255},
                   .centered = true});

    const std::pair<std::string, std::string> rows[] = {
        {std::string(TRANSLATE("Turn")), controls.turn},
        {std::string(TRANSLATE("Thrust")), controls.thrust},
        {std::string(TRANSLATE("Shoot")), controls.shoot},
        {std::string(TRANSLATE("Shield")), controls.shield},
        {std::string(TRANSLATE("Next Weapon")), controls.weapon},
    };

    for (int i = 0; i < 5; i++) {
      const int y = startY + i * rowStep;
      draw.drawText(rows[i].first + ":",
                    {.fontName = "default",
                     .fontSize = sdl2w::TEXT_SIZE_18,
                     .x = labelX,
                     .y = y,
                     .color = {140, 210, 255, 255},
                     .centered = false});
      draw.drawText(rows[i].second,
                    {.fontName = "default",
                     .fontSize = sdl2w::TEXT_SIZE_18,
                     .x = valueX,
                     .y = y,
                     .color = {255, 255, 255, 255},
                     .centered = false});
    }
  }
}

} // namespace ui
} // namespace program
