CXX = g++
CC = gcc
CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude -Isrc
CFLAGS = -Wall -O2 -Iinclude -Isrc
LDFLAGS = -Llib -lglfw3 -lopengl32 -lgdi32 -lwinmm

SRCS = src/main.cpp \
       src/Engine/Window.cpp \
       src/Engine/Shader.cpp \
       src/Engine/Camera.cpp \
       src/Engine/Mesh.cpp \
       src/Engine/Texture.cpp \
       src/Engine/AudioManager.cpp \
       src/Engine/InputManager.cpp \
       src/Engine/OrganicMesh.cpp \
       src/Player/Player.cpp \
       src/Entities/Villain.cpp \
       src/Entities/Obstacle.cpp \
       src/Entities/Collectible.cpp \
       src/Entities/PowerUp.cpp \
       src/Entities/Scenery.cpp \
       src/Worlds/WorldManager.cpp \
       src/Score/ScoreManager.cpp \
       src/UI/UIManager.cpp \
       src/UI/MainMenu.cpp \
       src/UI/WorldSelection.cpp \
       src/UI/HUD.cpp \
       src/UI/GameOver.cpp \
       src/UI/HowToPlay.cpp

C_SRCS = src/glew.c

OBJS = $(SRCS:.cpp=.o) $(C_SRCS:.c=.o)
TARGET = bin/Release/Disney_Run_Through_Stories.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin/Release
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@cp -f lib/glfw3.dll bin/Release/ 2>/dev/null || true
	@cp -f lib/glfw3.dll . 2>/dev/null || true
	@echo Build complete: $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
