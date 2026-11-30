# Target executable
TARGET = raiinet

# Source files
SRC = \
    types.cc \
    link.cc \
    link-impl.cc \
    linkdecorator.cc \
    linkdecorator-impl.cc \
    abilitycontext.cc \
    ability.cc \
    ability-impl.cc \
    board.cc \
    board-impl.cc \
    gamedisplay.cc \
    subject.cc \
    player.cc \
    player-impl.cc \
    game.cc \
    game-impl.cc \
    controller.cc \
    controller-impl.cc \
    window.cc \
    window-impl.cc \
    textdisplay.cc \
    textdisplay-impl.cc \
    graphicaldisplay.cc \
    graphicaldisplay-impl.cc \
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
