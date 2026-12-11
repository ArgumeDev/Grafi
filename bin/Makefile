# ============================================================
#  Makefile - Buckshot Roulette (C + raylib)
#  Uso (desde la RAIZ del proyecto):
#      make -f bin/Makefile            # compila (release)
#      make -f bin/Makefile debug      # compila con simbolos de depuracion
#      make -f bin/Makefile run        # compila y ejecuta
#      make -f bin/Makefile clean      # borra el ejecutable
#  Variables opcionales:
#      RAYLIB_PATH=/ruta/a/raylib   (si raylib no esta instalada en el sistema)
# ============================================================

TARGET   := bin/buckshot
SRC      := src/main.c
CC       := gcc
CFLAGS   := -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable -Isrc
RELEASE  := -O2
DEBUG    := -g -O0 -DDEBUG

# ---- Deteccion de sistema operativo ----
ifeq ($(OS),Windows_NT)
    PLATFORM := WINDOWS
    TARGET   := bin/buckshot.exe
    RAYLIB_PATH ?= C:/raylib/raylib
    CFLAGS   += -I$(RAYLIB_PATH)/src
    LDFLAGS  := -L$(RAYLIB_PATH)/src
    LDLIBS   := -lraylib -lopengl32 -lgdi32 -lwinmm
else
    UNAME := $(shell uname -s)
    ifeq ($(UNAME),Darwin)
        PLATFORM := MACOS
        LDLIBS   := -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    else
        PLATFORM := LINUX
        LDLIBS   := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    endif
    ifdef RAYLIB_PATH
        CFLAGS  += -I$(RAYLIB_PATH)/src
        LDFLAGS := -L$(RAYLIB_PATH)/src
    endif
endif

.PHONY: all release debug run clean info

all: release

release: CFLAGS += $(RELEASE)
release: $(TARGET)

debug: CFLAGS += $(DEBUG)
debug: $(TARGET)

$(TARGET): $(SRC)
	@echo "[BUILD] Plataforma: $(PLATFORM)"
	$(CC) $(SRC) -o $(TARGET) $(CFLAGS) $(LDFLAGS) $(LDLIBS)
	@echo "[OK] Ejecutable generado: $(TARGET)"

# El juego usa rutas relativas (assets/...), por eso se ejecuta desde la raiz.
run: release
	./$(TARGET)

clean:
	-rm -f bin/buckshot bin/buckshot.exe

info:
	@echo "Plataforma : $(PLATFORM)"
	@echo "Compilador : $(CC)"
	@echo "Salida     : $(TARGET)"
