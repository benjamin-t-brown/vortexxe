#pragma once

#include "game/actions/AbstractAction.h"
#include "game/state.h"
#include "game/utils/StructTimer.hpp"
#include "lib/sdl2w/Events.h"
#include "lib/sdl2w/Window.h"

namespace program {
namespace actions {

class SpawnPowerup : public AbstractAction {
protected:
  void act() override {
    State& state = *statePtr;
    state.powerups.push_back(std::unique_ptr<Powerup>(new Powerup({
        .anim = std::make_unique<sdl2w::Animation>(),
    })));
    Powerup& powerup = *state.powerups.back();
    powerup.type = type;
    double nextR = 14;

    switch (type) {
    case EXTRA_LIFE: {
      *powerup.anim = state.store->createAnimation("heart"); (*powerup.anim).start();
      break;
    }
    case POINTS_CANDY_SMALL:
    case POINTS_CANDY_MEDIUM:
    case SHIELD_RECHARGE:
    case ARMOR_UP: {
      *powerup.anim = state.store->createAnimation("candy"); (*powerup.anim).start();
      break;
    }
    case GUN_LEVEL_UP:
    case GUN_SPREAD_FIRE:
    case GUN_LARGE:
    case GUN_RAPID_FIRE: {
      *powerup.anim = state.store->createAnimation("capsule"); (*powerup.anim).start();
      break;
    }
    case POINTS_STAR: {
      *powerup.anim = state.store->createAnimation("star"); (*powerup.anim).start();
      break;
    }
    case BONUS_SHOOTING_STAR: {
      *powerup.anim = state.store->createAnimation("shooting_star"); (*powerup.anim).start();
      break;
    }
    case BONUS_MULTIPLIER_2: {
      *powerup.anim = state.store->createAnimation("bonus0"); (*powerup.anim).start();
      nextR = 17;
      break;
    }
    case BONUS_MULTIPLIER_3: {
      *powerup.anim = state.store->createAnimation("bonus1"); (*powerup.anim).start();
      nextR = 17;
      break;
    }
    case BONUS_MULTIPLIER_4: {
      *powerup.anim = state.store->createAnimation("bonus2"); (*powerup.anim).start();
      nextR = 17;
      break;
    }
    case BONUS_MULTIPLIER_5: {
      *powerup.anim = state.store->createAnimation("bonus3"); (*powerup.anim).start();
      nextR = 17;
      break;
    }
    default:
      return;
      break;
    }

    powerup.anim->start();

    powerup.physics.x = pos.first;
    powerup.physics.y = pos.second;
    powerup.physics.vx = startingMomentum.first;
    powerup.physics.vy = startingMomentum.second;
    powerup.physics.radius = nextR;
    structTimerStart(powerup.timer, 10000);
  }

public:
  const PowerupType type;
  const std::pair<double, double> pos;
  const std::pair<double, double> startingMomentum;

  SpawnPowerup(PowerupType type,
               std::pair<double, double> pos,
               std::pair<double, double> startingMomentum)
      : type(type), pos(pos), startingMomentum(startingMomentum) {}
};
} // namespace actions
} // namespace program
