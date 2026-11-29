# Target executable
TARGET = raiinet

# Source files
SRC = \
    src/types.cc \
    src/links/link.cc \
    src/links/link-impl.cc \
    src/links/linkdecorator.cc \
    src/links/linkdecorator-impl.cc \
    src/abilities/abilitycontext.cc \
    src/abilities/ability.cc \
    src/abilities/ability-impl.cc \
    src/core/board.cc \
    src/core/board-impl.cc \
    src/displays/gamedisplay.cc \
    src/displays/gamedisplay-impl.cc \
    src/core/subject.cc \
    src/core/player.cc \
    src/core/player-impl.cc \
    src/core/game.cc \
    src/core/game-impl.cc \
    src/core/controller.cc \
    src/core/controller-impl.cc \
    src/displays/window.cc \
    src/displays/window-impl.cc \
    src/displays/textdisplay.cc \
    src/displays/textdisplay-impl.cc \
    src/displays/graphicaldisplay.cc \
    src/displays/graphicaldisplay-impl.cc \
    setup.cc \
    setup-impl.cc \
    main.cc

# Dependencies
MODULES = vector sstream string iostream memory array \
          fstream cstdlib ctime exception stdexcept variant

ARGS =

# ====================================================================== #

COMP = g++-15.2.0
COMPFLAGS = -Wall -std=c++20 -fmodules-ts -Werror=vla
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR)
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@ -lX11

$(MODULEDIR):
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR)

.PHONY: all run clean
