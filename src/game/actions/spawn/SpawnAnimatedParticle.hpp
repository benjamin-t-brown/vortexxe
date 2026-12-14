#pragma once

#include "game/actions/AbstractAction.h"
#include "game/physics.hpp"
#include "game/state.h"
#include "game/utils/StructTimer.hpp"
#include "lib/sdl2w/Events.h"
#include "lib/sdl2w/Window.h"

namespace program {
namespace actions {

enum AnimatedParticleType {
  ASTEROID_EXPLOSION_BIG,
  ASTEROID_EXPLOSION_SMALL,
  PARTICLE_CAPSULE_EXPLOSION,
  PARTICLE_YES,
  PARTICLE_NO,
  PARTICLE_BOOST,
};

class SpawnAnimatedParticle : public AbstractAction {
protected:
  void act() override {
    State& state = *statePtr;
    state.particles.push_back(
        std::unique_ptr<AnimatedParticle>(new AnimatedParticle{
            .anim = std::make_unique<sdl2w::Animation>(),
        }));
    AnimatedParticle& p = *state.particles.back();

    switch (type) {
    case ASTEROID_EXPLOSION_BIG: {
      *p.anim = state.store->createAnimation("explosion"); (*p.anim).start();
      break;
    }
    case ASTEROID_EXPLOSION_SMALL: {
      *p.anim = state.store->createAnimation("explosion2"); (*p.anim).start();
      break;
    }
    case PARTICLE_YES: {
      *p.anim = state.store->createAnimation("yes"); (*p.anim).start();
      break;
    }
    case PARTICLE_NO: {
      *p.anim = state.store->createAnimation("no"); (*p.anim).start();
      break;
    }
    case PARTICLE_CAPSULE_EXPLOSION: {
      *p.anim = state.store->createAnimation("capsule_shatter"); (*p.anim).start();
      break;
    }
    case PARTICLE_BOOST: {
      auto [nextVx, nextVy] = getVector(state.ship.heading.angle, 0.1);
      
      *p.anim = state.store->createAnimation("boost"); (*p.anim).start();
      auto [offsetX1, offsetY1] = getVector(state.ship.heading.angle - 18, 20.);
      p.physics.vx -= nextVx;
      p.physics.vy -= nextVy;
      p.physics.x = pos.first - offsetX1;
      p.physics.y = pos.second - offsetY1;

      structTimerStart(p.timer, p.anim->totalDuration);
      p.anim->start();

      state.particles.push_back(
          std::unique_ptr<AnimatedParticle>(new AnimatedParticle{
              .anim = std::make_unique<sdl2w::Animation>(),
          }));
      AnimatedParticle& p2 = *state.particles.back();

      *p2.anim = state.store->createAnimation("boost"); (*p2.anim).start();
      auto [offsetX2, offsetY2] = getVector(state.ship.heading.angle + 18, 20.);
      p2.physics.vx -= nextVx;
      p2.physics.vy -= nextVy;
      p2.physics.x = pos.first - offsetX2;
      p2.physics.y = pos.second - offsetY2;

      structTimerStart(p2.timer, p2.anim->totalDuration);
      p2.anim->start();
      return;
      break;
    }
    default:
      return;
      break;
    }

    structTimerStart(p.timer, p.anim->totalDuration);
    p.anim->start();

    p.physics.x = pos.first;
    p.physics.y = pos.second;
  }

public:
  const AnimatedParticleType type;
  std::pair<double, double> pos;

  SpawnAnimatedParticle(AnimatedParticleType type,
                        std::pair<double, double> pos)
      : type(type), pos(pos) {}
};
} // namespace actions
} // namespace program
