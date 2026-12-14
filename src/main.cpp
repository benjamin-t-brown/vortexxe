#include "game/GameManager.h"
#include "game/state.h"
#include "lib/sdl2w/L10n.h"
#include "lib/sdl2w/Store.h"
#include "lib/sdl2w/Window.h"
#include "logger.h"
#ifdef __vita__
#include <SDL2/SDL_image.h>
#endif
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <memory>

void renderLoadingScreen(sdl2w::Window& window) {
  const std::vector<std::string> lines = {
      //
      "                                _(_)_ ",
      "                               (_)@(_)",
      "                                 (_)  ",
      " _                                |   ",
      "|_)  _  ._  o  _. ._ _  o ._    (\\|/) ",
      "|_) (/_ | | | (_| | | | | | |    \\|/  ",
      "^^^ ^^^^^^ _| ^^^^ ^^^  ^^^^^^ ^^^^^^ ",
      //
  };
  auto [windowWidth, windowHeight] = window.getRenderDims();
  const int x = windowWidth / 2;
  const int y = windowHeight / 2;
  auto& draw = window.getDraw();
  draw.setBackgroundColor({16, 30, 41, 255});
  draw.clearScreen();
  for (int i = 0; i < static_cast<int>(lines.size()); i++) {
    draw.drawText(lines[i],
                  {.fontName = "monofonto",
                   .fontSize = sdl2w::TEXT_SIZE_16,
                   .x = x,
                   .y = y + i * 20 - 100,
                   .color = {244, 126, 27, 255},
                   .centered = true});
  }
  draw.drawText("Have fun!",
                {.fontName = "monofonto",
                 .fontSize = sdl2w::TEXT_SIZE_24,
                 .x = x,
                 .y = y + 50,
                 .color = {255, 255, 255, 255},
                 .centered = true});
}

void setLanguage(int argc, char* argv[]) {
  std::string langArg = "en";
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--language" && (i + 1) < argc) {
      langArg = argv[++i];
    }
  }
  sdl2w::L10n::setLanguage(langArg);
}

int main(int argc, char* argv[]) {
#ifdef __vita__
  Logger::setLogToFile(true, "ux0:data/VORTEXXE/output.log");
#elif !defined(__EMSCRIPTEN__)
  Logger::setLogToFile(true);
#endif
  logger::info("Start program");
  srand(time(NULL));
  try {
    sdl2w::Window::init();
    sdl2w::Store store;
    sdl2w::Window window(store,
                         {.mode = sdl2w::DrawMode::GPU,
                          .title = "VortexXe",
                          .w = program::WINDOW_WIDTH,
                          .h = program::WINDOW_HEIGHT,
                          .x = 25,
                          .y = 50,
                          .renderW = program::WINDOW_WIDTH,
                          .renderH = program::WINDOW_HEIGHT});
    window.getDraw().setBackgroundColor({0, 0, 0, 255});
    window.setInitTimeMax(1000);

    store.loadAndStoreFont("monofonto", "assets/monofonto.ttf");
    store.createFontAlias("default", "monofonto");

    auto game = std::make_unique<program::GameManager>(window);
    auto& events = window.getEvents();

    window.startRenderLoop(
        [&]() {
          renderLoadingScreen(window);
          return true;
        },
        [&]() {
#ifdef __vita__
          if (SDL_Surface* bezelSurf = IMG_Load("app0:assets/vita_bezel.png")) {
            SDL_Texture* bezelTex = window.getDraw().createTexture(bezelSurf);
            SDL_FreeSurface(bezelSurf);
            if (bezelTex) {
              store.storeTexture("__vita_bezel", bezelTex);
              window.getDraw().setBezelTexture(bezelTex);
            }
          }
#endif
          game->load();
          window.setSoundPct(33);
          window.setMusicPct(33);
          sdl2w::L10n::setEnabled(true);
          sdl2w::L10n::init({"en", "la"});
          setLanguage(argc, argv);

          events.setKeyboardEvent(
              sdl2w::ON_KEY_PRESS,
              [&](std::string_view key, int) { game->handleKeyPress(std::string(key)); });

          logger::info("Start loop");
          game->start();
        },
        [&]() {
          window.getDraw().setBackgroundColor({70, 70, 70, 255});

#ifndef __EMSCRIPTEN__
          if (events.isKeyPressed("Escape")) {
            return false;
          }
#endif

          game->update(std::min(window.getDeltaTime(), 100));
          game->render();
          return true;
        });

    game.reset();
    store.clear();
    sdl2w::Window::unInit();
  } catch (const std::string& e) {
    Logger().get(LogType::ERROR) << e << Logger::endl;
  } catch (const std::exception& e) {
    Logger().get(LogType::ERROR) << e.what() << Logger::endl;
  }

  logger::info("End program");
  return 0;
}
