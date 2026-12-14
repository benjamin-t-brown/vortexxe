cmake_minimum_required(VERSION 3.15)
project(VORTEXXE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR})

option(EMSCRIPTEN_BUILD "Build for Emscripten" OFF)

if(EMSCRIPTEN_BUILD)
  message(STATUS "Configuring for Emscripten")
  add_compile_options(-Oz -flto -s USE_SDL=2 -s USE_SDL_IMAGE=2 -s USE_SDL_MIXER=2
                      -s SDL2_IMAGE_FORMATS='["png"]' -s USE_SDL_TTF=2 -s USE_SDL_GFX=2
                      -s ALLOW_MEMORY_GROWTH=1 -s SAFE_HEAP=0 -s ASSERTIONS=1
                      -s INITIAL_MEMORY=326565888 -s ENVIRONMENT=web)
  add_link_options(-s EXPORTED_FUNCTIONS='["_main","_enableSound","_disableSound","_setVolume","_setKeyDown","_setKeyUp","_setKeyStatus","_sendEvent"]'
                   -s EXPORTED_RUNTIME_METHODS='["ccall"]')
endif()

if(VITA)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -Wall -Wno-psabi")
elseif(NOT EMSCRIPTEN_BUILD)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g -Wall")
endif()

set(ALL_SOURCES
    main.cpp
    LibHTML.cpp
    game/GameManager.cpp
    client/Render.cpp
    client/Ui.cpp
    client/ProgressBar.cpp
    lib/hiscore/hiscore.cpp
)

add_executable(${PROJECT_NAME} ${ALL_SOURCES})

if(VITA)
  include("${VITASDK}/share/vita.cmake" REQUIRED)
  set(VITA_APP_NAME "VortexXE")
  set(VITA_TITLEID  "VSDK00017")
  set(VITA_VERSION  "01.00")

  target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/sdl2w/libsdl2w.a
    SDL2_image
    SDL2_ttf
    SDL2_mixer
    SDL2_gfx
    SDL2
    freetype
    harfbuzz
    freetype
    png
    jpeg
    webpdemux
    webp
    bz2
    vorbisfile
    vorbis
    ogg
    FLAC
    opusfile
    opus
    modplug
    xmp-lite
    z
    m
    pthread
    SceDisplay_stub
    SceCtrl_stub
    SceAudio_stub
    SceAudioIn_stub
    SceSysmodule_stub
    SceGxm_stub
    SceCommonDialog_stub
    SceAppMgr_stub
    SceTouch_stub
    SceHid_stub
    SceMotion_stub
    ScePower_stub
    SceIofilemgr_stub
  )

  vita_create_self(eboot.bin ${PROJECT_NAME})
  vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} eboot.bin
    VERSION ${VITA_VERSION}
    NAME ${VITA_APP_NAME}
    FILE ${CMAKE_SOURCE_DIR}/assets assets
    FILE ${CMAKE_SOURCE_DIR}/sce_sys/icon0.png sce_sys/icon0.png
    FILE ${CMAKE_SOURCE_DIR}/sce_sys/pic0.png sce_sys/pic0.png
    FILE ${CMAKE_SOURCE_DIR}/sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
    FILE ${CMAKE_SOURCE_DIR}/sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
    FILE ${CMAKE_SOURCE_DIR}/sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml
  )
elseif(EMSCRIPTEN_BUILD)
  target_link_libraries(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/lib/sdl2w/libsdl2w.a)
elseif(WIN32)
  target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/sdl2w/libsdl2w.a
    mingw32 SDL2main SDL2 SDL2_image SDL2_ttf SDL2_mixer SDL2_gfx
  )
elseif(APPLE)
  target_include_directories(${PROJECT_NAME} PRIVATE /opt/homebrew/include /usr/local/include)
  target_link_directories(${PROJECT_NAME} PRIVATE /opt/homebrew/lib /usr/local/lib)
  target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/sdl2w/libsdl2w.a
    SDL2main SDL2 SDL2_image SDL2_ttf SDL2_mixer SDL2_gfx
  )
else()
  target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/sdl2w/libsdl2w.a
    SDL2main SDL2 SDL2_image SDL2_ttf SDL2_mixer SDL2_gfx
  )
endif()

add_custom_target(run
  COMMAND $<TARGET_FILE:${PROJECT_NAME}>
  DEPENDS ${PROJECT_NAME}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
