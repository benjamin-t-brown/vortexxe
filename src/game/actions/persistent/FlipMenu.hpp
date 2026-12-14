#pragma once

#include "game/state.h"
#include "game/utils/StructTimer.hpp"

namespace program {
namespace actions {

class FlipMenu : public AbstractAction {
protected:
  void act() override {
    State& state = *statePtr;

    if (structTimerIsComplete(state.menuTimer)) {
#ifdef __vita__
      state.menuInd = (state.menuInd + 1) % 2;
#else
      state.menuInd = (state.menuInd + 1) % 3;
#endif
      structTimerStart(state.menuTimer);
    }
  }
};

} // namespace actions
} // namespace program
