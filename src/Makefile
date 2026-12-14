EXE=VORTEXXE
EXE_SUFFIX=

MAIN_ALL=main.cpp

CODE=\
LibHTML.cpp\
game/GameManager.cpp\
client/Render.cpp\
client/Ui.cpp\
client/ProgressBar.cpp

LIB_CODE=\
lib/hiscore/hiscore.cpp

TARGET ?= native

SDL2W_REPO_URL = https://github.com/benjamin-t-brown/sdl2w.git
SDL2W_DIR_NAME = ../sdl2w
SDL2W_BUILD_OUTPUT_DIR = $(SDL2W_DIR_NAME)/sdl2w

MAIN_ALL_OBJECT=$(MAIN_ALL:.cpp=.o)
OBJECTS=$(CODE:.cpp=.o)
LIB_OBJECTS=$(LIB_CODE:.cpp=.o)

DEPENDS := $(patsubst %.cpp,%.d,$(CODE)) main.d
LIB_DEPENDS := $(patsubst %.cpp,%.d,$(LIB_CODE))

SDL2W_STAMP = $(SDL2W_DIR_NAME)/.source_ok
SDL2W_LIB = lib/sdl2w/libsdl2w.a

EMCC_SDL_PORTS=\
-s USE_SDL=2\
-s USE_SDL_IMAGE=2\
-s USE_SDL_MIXER=2\
-s SDL2_MIXER_FORMATS='["ogg"]'\
-s SDL2_IMAGE_FORMATS='["png"]'\
-s USE_SDL_TTF=2\
-s USE_SDL_GFX=2

EMCC_LIBS=\
$(EMCC_SDL_PORTS)\
-s ALLOW_MEMORY_GROWTH=1\
-s SAFE_HEAP=0\
-s ASSERTIONS=1\
-s INITIAL_MEMORY=326565888\
-s ENVIRONMENT=web\
-s DISABLE_EXCEPTION_CATCHING=0\
-lidbfs.js

EMCC_EXPORTED=\
-s EXPORTED_FUNCTIONS='[\
 "_main",\
 "_enableSound",\
 "_disableSound",\
 "_setVolume",\
 "_setKeyDown",\
 "_setKeyUp",\
 "_setKeyStatus",\
 "_sendEvent",\
 "_setControlLabels"\
]'\
-s EXPORTED_RUNTIME_METHODS=['ccall']

DEBUG = true
LIBS += -Llib/sdl2w -lsdl2w
INCLUDES += -I.

ifeq ($(TARGET),wasm)
    FLAGS = -Wall -std=c++23 -Oz $(EMCC_SDL_PORTS)
    LIBS += $(EMCC_LIBS) $(EMCC_EXPORTED) --preload-file assets
    EXE_SUFFIX = .js
    CXX = em++
else
    FLAGS = -O0 -Wall -std=c++23 -fno-omit-frame-pointer
    ifndef CXX
        CXX = g++
    endif
    ifeq ($(OS),Windows_NT)
        LIBS += -mconsole -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lSDL2_gfx
    else
        UNAME_S := $(shell uname -s)
        ifeq ($(UNAME_S),Darwin)
            LIBS += -L/opt/homebrew/lib -L/usr/local/lib -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lSDL2_gfx
            INCLUDES += -I/opt/homebrew/include -I/usr/local/include
        else
            LIBS += -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lSDL2_gfx
        endif
    endif
    ifeq ($(DEBUG),true)
        FLAGS += -g
    endif
endif

.PHONY: all sdl2w sdl2w_rebuild sdl2w_wasm sdl2w_vita _copy_sdl2w_artifacts js vita run clean

all: sdl2w
	$(MAKE) $(EXE)

$(EXE): $(OBJECTS) $(LIB_OBJECTS) $(MAIN_ALL_OBJECT) $(SDL2W_LIB)
	$(CXX) $(FLAGS) $(INCLUDES) $(MAIN_ALL_OBJECT) $(OBJECTS) $(LIB_OBJECTS) -o $(EXE)$(EXE_SUFFIX) $(LIBS)

sdl2w: $(SDL2W_LIB)

sdl2w_rebuild: $(SDL2W_STAMP)
	$(MAKE) -C "$(SDL2W_DIR_NAME)/src" native
	@$(MAKE) _copy_sdl2w_artifacts

$(SDL2W_STAMP):
	@if [ ! -d $(SDL2W_DIR_NAME) ]; then \
		echo "Directory $(SDL2W_DIR_NAME) not found. Cloning $(SDL2W_REPO_URL) into $(SDL2W_DIR_NAME)..."; \
		git clone -b main $(SDL2W_REPO_URL) $(SDL2W_DIR_NAME); \
	else \
		echo "Directory $(SDL2W_DIR_NAME) found. Assuming it is the sdl2w repository."; \
	fi
	@touch $@

$(SDL2W_LIB): $(SDL2W_STAMP)
	@echo "Building standard sdl2w library (running 'make native' in $(SDL2W_DIR_NAME)/src)...";
	$(MAKE) -C "$(SDL2W_DIR_NAME)/src" native
	@$(MAKE) _copy_sdl2w_artifacts

sdl2w_wasm: $(SDL2W_STAMP)
	@echo "Building sdl2w library for WebAssembly (running 'make wasm' in $(SDL2W_DIR_NAME)/src)...";
	$(MAKE) -C "$(SDL2W_DIR_NAME)/src" wasm
	@$(MAKE) _copy_sdl2w_artifacts

sdl2w_vita: $(SDL2W_STAMP)
	@echo "Building sdl2w library for PS Vita (running 'make vita' in $(SDL2W_DIR_NAME)/src)...";
	$(MAKE) -C "$(SDL2W_DIR_NAME)/src" vita
	@$(MAKE) _copy_sdl2w_artifacts

_copy_sdl2w_artifacts:
	@mkdir -p lib/sdl2w
	@echo "Copying sdl2w artifacts from $(SDL2W_BUILD_OUTPUT_DIR) to lib/sdl2w..."
	@cp -f $(SDL2W_BUILD_OUTPUT_DIR)/lib/libsdl2w.a lib/sdl2w/
	@cp -f $(SDL2W_BUILD_OUTPUT_DIR)/include/*.h lib/sdl2w/

-include $(DEPENDS)
-include $(LIB_DEPENDS)

%.o: %.cpp
	$(CXX) $(FLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

run:
	./$(EXE)

js: sdl2w_wasm
	rm -f $(OBJECTS) $(LIB_OBJECTS) $(MAIN_ALL_OBJECT)
	$(MAKE) TARGET=wasm $(EXE)
	mv $(EXE).js ../web/
	mv $(EXE).data ../web/
	mv $(EXE).wasm ../web/

vita: sdl2w_vita
	cmake -S . -B ../build-vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$${VITASDK:-C:/progs/vitasdk}/share/vita.toolchain.cmake
	cmake --build ../build-vita

clean:
	rm -f $(OBJECTS) $(LIB_OBJECTS) $(MAIN_ALL_OBJECT)
	rm -f $(DEPENDS) $(LIB_DEPENDS)
	rm -f $(EXE) $(EXE).exe $(EXE).js $(EXE).wasm $(EXE).data
	rm -rf main.d .build lib/sdl2w ../build-vita
	rm -rf $(SDL2W_BUILD_OUTPUT_DIR) $(SDL2W_DIR_NAME)/src/build/ $(SDL2W_STAMP)
