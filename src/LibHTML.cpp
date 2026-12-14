#include "LibHTML.h"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#include <cstdlib>
#endif

namespace libhtml {

static ControlHints makeDefaultControlHints() {
#ifdef __vita__
  return {
      .turn = "D-Pad / L-Stick",
      .thrust = "Up / Square / R",
      .shoot = "Cross",
      .shield = "Circle / L",
      .weapon = "Down / Triangle",
  };
#else
  return {
      .turn = "Left / Right",
      .thrust = "Up / Z",
      .shoot = "Space / X",
      .shield = "Shift / C",
      .weapon = "Down",
  };
#endif
}

static ControlHints g_controlHints = makeDefaultControlHints();

const ControlHints& getControlHints() { return g_controlHints; }

void setControlHints(const std::string& turn,
                     const std::string& thrust,
                     const std::string& shoot,
                     const std::string& shield,
                     const std::string& weapon) {
  if (!turn.empty()) {
    g_controlHints.turn = turn;
  }
  if (!thrust.empty()) {
    g_controlHints.thrust = thrust;
  }
  if (!shoot.empty()) {
    g_controlHints.shoot = shoot;
  }
  if (!shield.empty()) {
    g_controlHints.shield = shield;
  }
  if (!weapon.empty()) {
    g_controlHints.weapon = weapon;
  }
}

void loadControlHintsFromHost() {
#ifdef __EMSCRIPTEN__
  auto readField = [](const char* field) -> std::string {
    char* ptr = reinterpret_cast<char*>(EM_ASM_PTR(
        {
          var key = UTF8ToString($0);
          var src = null;
          if (typeof window !== 'undefined') {
            if (window.Lib && typeof window.Lib.getControlLabels === 'function') {
              src = window.Lib.getControlLabels();
            } else if (window.VORTEXXE_CONTROLS) {
              src = window.VORTEXXE_CONTROLS;
            }
          }
          if (!src || typeof src[key] !== 'string' || !src[key].length) {
            return 0;
          }
          return stringToNewUTF8(src[key]);
        },
        field));
    if (!ptr) {
      return "";
    }
    std::string val(ptr);
    std::free(ptr);
    return val;
  };

  setControlHints(readField("turn"),
                  readField("thrust"),
                  readField("shoot"),
                  readField("shield"),
                  readField("weapon"));
#endif
}

void notifyGameStarted() {
#ifdef __EMSCRIPTEN__
  const std::string script = std::string("window.Lib.notifyGameStarted()");
  emscripten_run_script(script.c_str());
#endif
}
void notifyGameReady() {
#ifdef __EMSCRIPTEN__
  const std::string script = std::string("window.Lib.notifyGameReady()");
  emscripten_run_script(script.c_str());
#endif
}
void notifyGameCompleted(int score) {
#ifdef __EMSCRIPTEN__
  const std::string script = std::string("window.Lib.notifyGameCompleted(" +
                                         std::to_string(score) + ")");
  emscripten_run_script(script.c_str());
#endif
}
} // namespace libhtml

#ifdef __EMSCRIPTEN__
extern "C" {
EMSCRIPTEN_KEEPALIVE
void setControlLabels(const char* turn,
                      const char* thrust,
                      const char* shoot,
                      const char* shield,
                      const char* weapon) {
  libhtml::setControlHints(turn ? turn : "",
                           thrust ? thrust : "",
                           shoot ? shoot : "",
                           shield ? shield : "",
                           weapon ? weapon : "");
}
}
#endif
