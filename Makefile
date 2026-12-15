CC       := gcc
CXX      := g++
CXXFLAGS := -O2
INCLUDES := -Iinclude -Isrc
LDFLAGS  := -Llib
LDLIBS   := -lglfw3dll -lopengl32 -lgdi32

TARGET   := bin/main.exe
GLAD_OBJ := bin/glad.o
HEADERS  := $(wildcard src/*.h)

TEXTURES       := grass.png wood.png leaves.png fire.png
TEXTURE_COPIES := $(addprefix bin/,$(notdir $(wildcard *.png)))

ifneq ($(wildcard lib/glfw3.dll),)
DLL_COPY := bin/glfw3.dll
endif

$(foreach t,$(TEXTURES),$(if $(or $(wildcard $(t)),$(wildcard bin/$(t))),,$(warning $(t) not found in the project root or bin/)))
ifeq ($(or $(wildcard lib/glfw3.dll),$(wildcard bin/glfw3.dll)),)
$(warning glfw3.dll not found in lib/ or bin/)
endif

all: $(TARGET) $(DLL_COPY) $(TEXTURE_COPIES)

$(GLAD_OBJ): src/glad.c include/glad/glad.h
	$(CC) -c src/glad.c -o $@ $(INCLUDES)

$(TARGET): src/main.cpp $(GLAD_OBJ) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/main.cpp $(GLAD_OBJ) -o $@ $(INCLUDES) $(LDFLAGS) $(LDLIBS)

bin/glfw3.dll: lib/glfw3.dll
	copy /Y lib\glfw3.dll bin\glfw3.dll >nul

bin/%.png: %.png
	copy /Y $(subst /,\,$<) $(subst /,\,$@) >nul

run: all
	cd bin && main.exe

clean:
	-del /Q bin\main.exe bin\glad.o

.PHONY: all run clean