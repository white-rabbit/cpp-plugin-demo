CXX ?= g++
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -fPIC -Iinclude

UNAME := $(shell uname)
ifeq ($(UNAME),Darwin)
	SHLIB_FLAGS := -dynamiclib
	LDLIB :=
else
	SHLIB_FLAGS := -shared
	LDLIB := -ldl
endif

ENEMY_PLUGIN_SRC 	:= src/plugin/enemy_plugin.cpp
WEAPON_PLUGIN_SRC 	:= src/plugin/weapon_plugin.cpp

HOST_SRC   := src/host/main.cpp src/host/plugin.cpp
HEADERS    := include/abi.h include/abi_helper.h include/components.h include/fields.h

all: build/enemy_plugin.so build/weapon_plugin.so build/run

# External plugins
build/enemy_plugin.so: $(ENEMY_PLUGIN_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SHLIB_FLAGS) -o $@ $(ENEMY_PLUGIN_SRC)

build/weapon_plugin.so: $(WEAPON_PLUGIN_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SHLIB_FLAGS) -o $@ $(WEAPON_PLUGIN_SRC)

# Host executable
build/run: $(HOST_SRC) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) -o $@ $(HOST_SRC) $(LDLIB)

build:
	mkdir -p build

.PHONY: clean
clean:
	rm -f build/enemy_plugin.so build/weapon_plugin.so build/run

