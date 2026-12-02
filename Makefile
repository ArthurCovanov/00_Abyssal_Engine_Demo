# Makefile of the Abyssal Engine Demo: compile src/main.c -> obj/main.o,
# link bin/main (Windows icon resource included on Windows) against the
# installed Abyssal libraries (static) and the system dependencies
# (dynamic), then build the SPIR-V shaders (bld/Makefile_shaders), copy the
# launcher translations (bld/Makefile_resources), compile the demo
# translations (bld/Makefile_locales) and copy the runtime DLLs next to the
# executable (bld/Makefile_dlls). The app root for every relative path is
# the directory holding bin/main.exe (src/main.c).
#
# Build flow: build = $(TARGET) shaders resources locales dlls
#
# Variables are overridden by build_win.sh for the staged install under
# the MSYS2 /usr/local prefix (or ABYSSAL_LOCAL_PREFIX); this file never writes there.
#
# Detect OS
UNAME_S := $(shell uname -s)

CC  = gcc
PP  = g++
CAR = ar

MODE ?= debug
CFLAGS_COMMON  := -m64 -Wall -fmessage-length=0
CFLAGS_DEBUG   := -O0 -DDEBUG -g -fno-omit-frame-pointer
CFLAGS_RELEASE := -O2 -DNDEBUG
CFLAGS   = $(CFLAGS_COMMON) $(CFLAGS_$(shell echo $(MODE) | tr a-z A-Z))
CPPFLAGS = $(CFLAGS) -std=c++14

# Libraries: libabyssal_launcher + libabyssal_platform_glfw + libabyssal_engine
# (installed in $(PREFIX); see ../../abyssal-engine README), linked statically
# like c_utils / vulkan_utils; system deps (incl. glfw3) are linked dynamically.
PKGCMD   = pkg-config --dont-define-prefix
PKGLOCAL = /usr/local/pkgconfig
PREFIX  ?= /usr/local

PKGCCFLAGS_INSTALLED   =
PKGCCFLAGS_LOCAL       = `PKG_CONFIG_PATH=${PKGLOCAL} ${PKGCMD} --cflags abyssal_engine abyssal_platform_glfw abyssal_launcher`
PKGCCFLAGS_THIRD_PARTY =
PKGCCFLAGS = ${PKGCCFLAGS_INSTALLED} ${PKGCCFLAGS_LOCAL} $(PKGCCFLAGS_THIRD_PARTY)

ifeq ($(UNAME_S), Linux)
	PKGCLIBS = `${PKGCMD} --libs gtk4 glfw3 vulkan openal vorbis ogg vorbisfile cairo freetype2 x11` -lpng -lz -lfontconfig
else
	PKGCLIBS = `${PKGCMD} --libs gtk4 glfw3 vulkan openal vorbis ogg vorbisfile cairo freetype2` -lpng -lz -lfontconfig -lgdi32 -lintl
endif
# Static order: launcher, platform (before engine), engine, then utils.
PKGCLIBS_LOCAL         = -Wl,-Bstatic `PKG_CONFIG_PATH=${PKGLOCAL} ${PKGCMD} --libs abyssal_launcher abyssal_platform_glfw abyssal_engine` -lvulkan_utils -lc_utils -Wl,-Bdynamic
PKGCLIBS_THIRD_PARTY   = -Wl,-Bstatic -lsqlite -linih -Wl,-Bdynamic

GCC = $(CC) $(CFLAGS)
GPP = $(PP) $(CPPFLAGS)

SDIR = src
# Headers live next to their sources
IDIR = $(SDIR)
LDIR = lib
ODIR = obj
TDIR = bin

all: build

include bld/Makefile_game
include bld/Makefile_shaders
include bld/Makefile_resources
include bld/Makefile_dlls
include bld/Makefile_locales

clean: clean_game clean_locales clean_shaders

.PHONY: build rebuild install uninstall all clean debug release run resources dlls locales shaders clean_game clean_locales clean_shaders

build:     $(TARGET) shaders resources locales dlls
rebuild:   clean build
install:
uninstall:
debug:
	$(MAKE) rebuild MODE=debug
release:
	$(MAKE) rebuild MODE=release
run:
	$(TARGET)
