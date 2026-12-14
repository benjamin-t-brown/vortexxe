#pragma once

#include <string>

namespace libhtml {

struct ControlHints {
  std::string turn;
  std::string thrust;
  std::string shoot;
  std::string shield;
  std::string weapon;
};

void notifyGameStarted();
void notifyGameReady();
void notifyGameCompleted(int score);

const ControlHints& getControlHints();
void setControlHints(const std::string& turn,
                     const std::string& thrust,
                     const std::string& shoot,
                     const std::string& shield,
                     const std::string& weapon);
void loadControlHintsFromHost();
} // namespace libhtml
