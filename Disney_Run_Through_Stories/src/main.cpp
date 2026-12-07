#include "Engine/Window.h"
#include "Engine/Shader.h"
#include "Engine/Camera.h"
#include "Engine/Mesh.h"
#include "Engine/Lighting.h"
#include "Engine/AudioManager.h"
#include "Engine/InputManager.h"
#include "Player/Player.h"
#include "Entities/Villain.h"
#include "Worlds/WorldManager.h"
#include "Score/ScoreManager.h"
#include "UI/UIManager.h"
#include "UI/MainMenu.h"
#include "UI/WorldSelection.h"
#include "UI/HUD.h"
#include "UI/GameOver.h"
#include "UI/HowToPlay.h"

#include <iostream>
#include <vector>

enum class GameState {
    MainMenu,
    WorldSelection,
    Playing,
    Paused,
    GameOver,
    HowToPlay
};

// Generates a simple unit cube mesh for the skybox gradient
Mesh* createSkyboxCube() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    float s = 1.0f;
    glm::vec3 positions[8] = {
        glm::vec3(-s, -s, -s), glm::vec3(s, -s, -s), glm::vec3(s, s, -s), glm::vec3(-s, s, -s),
        glm::vec3(-s, -s,  s), glm::vec3(s, -s,  s), glm::vec3(s, s,  s), glm::vec3(-s, s,  s)
    };

    for (int i = 0; i < 8; ++i) {
        verts.emplace_back(positions[i], glm::vec3(0.0f), glm::vec2(0.0f), glm::vec4(1.0f));
    }

    unsigned int indices[36] = {
        0, 2, 1, 0, 3, 2, // Front
        1, 6, 5, 1, 2, 6, // Right
        5, 7, 4, 5, 6, 7, // Back
        4, 3, 0, 4, 7, 3, // Left
        3, 6, 2, 3, 7, 6, // Top
        4, 1, 5, 4, 0, 1  // Bottom
    };

    for (int i = 0; i < 36; ++i) inds.push_back(indices[i]);
    return new Mesh(verts, inds);
}

int main(int argc, char* argv[]) {
    std::cout << "========================================================\n"
              << "   DISNEY: RUN THROUGH THE STORIES\n"
              << "   Native C++ & Modern OpenGL 3.3 Core Profile\n"
              << "   Fundamentals of Computer Graphics (FCG) Implementation\n"
              << "========================================================\n";

    // 1. Initialize Window & OpenGL 3.3 Context
    Window window(1280, 720, "Disney: Run Through the Stories [OpenGL 3.3 Core Profile]");
    if (!window.getNativeWindow()) {
        std::cerr << "[FATAL] Failed to create game window." << std::endl;
        return -1;
    }

    // 2. Initialize Subsystems
    AudioManager::getInstance().init();
    InputManager::getInstance().init(window.getNativeWindow());
    ScoreManager::getInstance().init();
    UIManager::getInstance().init(1280, 720);

    // 3. Load Shaders
    Shader standardShader("assets/shaders/standard.vert", "assets/shaders/standard.frag");
    Shader skyboxShader("assets/shaders/skybox.vert", "assets/shaders/skybox.frag");
    Mesh* skyboxCube = createSkyboxCube();

    // 4. Initialize Core Entities & World Manager
    WorldManager worldManager;
    worldManager.init(0); // Cinderella by default

    Player player;
    player.init(0);

    Villain villain;
    villain.init(0);

    Camera camera;

    // 5. Initialize UI Screens
    MainMenu mainMenu;
    WorldSelection worldSelection;
    worldSelection.init(worldManager.getAllWorlds());
    HUD hud;
    GameOver gameOver;
    HowToPlay howToPlay;

    GameState state = GameState::MainMenu;
    std::string defeatReason = "CAUGHT BY LADY TREMAINE!";
    bool showDebug = false;

    double lastTime = glfwGetTime();

    // -------------------------------------------------------------
    // MAIN GAMEPLAY & RENDERING LOOP
    // -------------------------------------------------------------
    while (!window.shouldClose()) {
        double currentTime = glfwGetTime();
        float dt = static_cast<float>(currentTime - lastTime);
        lastTime = currentTime;
        if (dt > 0.1f) dt = 0.1f; // Clamp delta time spike

        window.pollEvents();
        InputManager& input = InputManager::getInstance();

        // Screen dimension sync
        UIManager::getInstance().updateDimensions(window.getWidth(), window.getHeight());

        // Global key toggles
        if (input.isActionPressed(InputAction::Mute)) {
            AudioManager::getInstance().toggleMute();
        }
        if (input.isActionPressed(InputAction::ToggleDebug)) {
            showDebug = !showDebug;
        }

        // ---------------------------------------------------------
        // STATE UPDATE & INPUT PROCESSING
        // ---------------------------------------------------------
        if (state == GameState::MainMenu) {
            mainMenu.update(dt);
            if (input.isActionPressed(InputAction::Jump)) mainMenu.navigateUp();
            if (input.isActionPressed(InputAction::Slide)) mainMenu.navigateDown();
            if (input.isActionPressed(InputAction::Select)) {
                MainMenuAction act = mainMenu.selectCurrent();
                if (act == MainMenuAction::Play) {
                    state = GameState::WorldSelection;
                    AudioManager::getInstance().playWorldVoice(worldSelection.getSelectedWorldIndex());
                } else if (act == MainMenuAction::HowToPlay) {
                    state = GameState::HowToPlay;
                } else if (act == MainMenuAction::Exit) {
                    window.close();
                }
            }
            if (input.isMouseClicked()) {
                MainMenuAction act = mainMenu.handleClick(input.getMouseX(), input.getMouseY());
                if (act == MainMenuAction::Play) {
                    state = GameState::WorldSelection;
                    AudioManager::getInstance().playWorldVoice(worldSelection.getSelectedWorldIndex());
                } else if (act == MainMenuAction::HowToPlay) {
                    state = GameState::HowToPlay;
                } else if (act == MainMenuAction::Exit) {
                    window.close();
                }
            }
        }
        else if (state == GameState::WorldSelection) {
            worldSelection.update(dt);
            if (input.isActionPressed(InputAction::MoveLeft)) worldSelection.navigateLeft();
            if (input.isActionPressed(InputAction::MoveRight)) worldSelection.navigateRight();
            if (input.isActionPressed(InputAction::Jump)) worldSelection.navigateUp();
            if (input.isActionPressed(InputAction::Slide)) worldSelection.navigateDown();
            if (input.isActionPressed(InputAction::Pause)) state = GameState::MainMenu;

            if (input.isActionPressed(InputAction::Select)) {
                WorldSelectionAction act = worldSelection.selectCurrent();
                if (act == WorldSelectionAction::StartGame) {
                    int chosen = worldSelection.getSelectedWorldIndex();
                    worldManager.setWorld(chosen);
                    player.setCharacter(chosen);
                    player.reset();
                    villain.setVillain(chosen);
                    villain.reset();
                    camera.reset();
                    ScoreManager::getInstance().reset();
                    state = GameState::Playing;
                }
            }
            if (input.isMouseClicked()) {
                WorldSelectionAction act = worldSelection.handleClick(input.getMouseX(), input.getMouseY());
                if (act == WorldSelectionAction::StartGame) {
                    int chosen = worldSelection.getSelectedWorldIndex();
                    worldManager.setWorld(chosen);
                    player.setCharacter(chosen);
                    player.reset();
                    villain.setVillain(chosen);
                    villain.reset();
                    camera.reset();
                    ScoreManager::getInstance().reset();
                    state = GameState::Playing;
                } else if (act == WorldSelectionAction::Back) {
                    state = GameState::MainMenu;
                }
            }
        }
        else if (state == GameState::Playing) {
            if (input.isActionPressed(InputAction::Pause)) {
                state = GameState::Paused;
            }

            // In-game runner controls
            if (input.isActionPressed(InputAction::MoveLeft)) player.moveLeft();
            if (input.isActionPressed(InputAction::MoveRight)) player.moveRight();
            if (input.isActionPressed(InputAction::Jump)) player.jump();
            if (input.isActionPressed(InputAction::Slide)) player.slide();

            // Entity updates
            player.update(dt);
            worldManager.update(dt, player);

            // Dynamic Story World Progression (changes worlds upon score/time threshold)
            float runTime = static_cast<float>(glfwGetTime());
            if (worldManager.checkStoryProgression(ScoreManager::getInstance().getCurrentScore(), runTime)) {
                worldManager.advanceToNextWorld(player, villain);
            }

            bool playerStumbled = (player.getAnimationState() == AnimationState::Stumbling ||
                                   player.getAnimationState() == AnimationState::HitReaction);

            if (playerStumbled) {
                camera.addTrauma(0.45f); // Camera trauma shake
            }

            villain.update(dt, player.getPosition(), playerStumbled);

            // Update scores
            ScoreManager::getInstance().update(dt, player.getForwardSpeed());
            if (worldManager.getActivePowerUpType() == 2) {
                ScoreManager::getInstance().setMultiplier(2);
            } else {
                ScoreManager::getInstance().setMultiplier(1);
            }

            camera.update(dt, player.getPosition(), false);
            hud.update(dt);

            // Check game over triggers
            if (villain.isPlayerCaught()) {
                player.takeDamage(3);
                defeatReason = "CAUGHT BY " + worldManager.getCurrentWorld().villain + "!";
                ScoreManager::getInstance().saveScore(worldManager.getCurrentWorldIndex());
                camera.setCinematicMode(true);
                state = GameState::GameOver;
            } else if (player.getAnimationState() == AnimationState::Defeat) {
                villain.forceCatch();
                defeatReason = "CRASHED INTO AN OBSTACLE!";
                ScoreManager::getInstance().saveScore(worldManager.getCurrentWorldIndex());
                camera.setCinematicMode(true);
                state = GameState::GameOver;
            }
        }
        else if (state == GameState::Paused) {
            if (input.isActionPressed(InputAction::Pause) || input.isActionPressed(InputAction::Select) || input.isActionPressed(InputAction::Jump)) {
                state = GameState::Playing;
            }
        }
        else if (state == GameState::GameOver) {
            camera.update(dt, player.getPosition(), true);
            gameOver.update(dt);

            if (input.isActionPressed(InputAction::Jump)) gameOver.navigateUp();
            if (input.isActionPressed(InputAction::Slide)) gameOver.navigateDown();
            if (input.isActionPressed(InputAction::Select)) {
                GameOverAction act = gameOver.selectCurrent();
                if (act == GameOverAction::Retry) {
                    player.reset();
                    villain.reset();
                    camera.reset();
                    worldManager.reset();
                    ScoreManager::getInstance().reset();
                    state = GameState::Playing;
                } else if (act == GameOverAction::ChangeWorld) {
                    state = GameState::WorldSelection;
                } else if (act == GameOverAction::MainMenu) {
                    state = GameState::MainMenu;
                }
            }
            if (input.isMouseClicked()) {
                GameOverAction act = gameOver.handleClick(input.getMouseX(), input.getMouseY());
                if (act == GameOverAction::Retry) {
                    player.reset();
                    villain.reset();
                    camera.reset();
                    worldManager.reset();
                    ScoreManager::getInstance().reset();
                    state = GameState::Playing;
                } else if (act == GameOverAction::ChangeWorld) {
                    state = GameState::WorldSelection;
                } else if (act == GameOverAction::MainMenu) {
                    state = GameState::MainMenu;
                }
            }
        }
        else if (state == GameState::HowToPlay) {
            howToPlay.update(dt);
            if (input.isActionPressed(InputAction::Pause) || input.isActionPressed(InputAction::Select)) {
                state = GameState::MainMenu;
            }
            if (input.isMouseClicked()) {
                if (howToPlay.handleClick(input.getMouseX(), input.getMouseY())) {
                    state = GameState::MainMenu;
                }
            }
        }

        input.update();

        // ---------------------------------------------------------
        // GRAPHICS RENDERING PASS (OpenGL 3.3 Core)
        // ---------------------------------------------------------
        WorldLighting lighting = worldManager.getCurrentLighting();
        glClearColor(lighting.fogColor.r, lighting.fogColor.g, lighting.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float aspect = window.getAspectRatio();
        glm::mat4 projection = camera.getProjectionMatrix(aspect);
        glm::mat4 view = camera.getViewMatrix();

        // 1. Skybox Background Gradient Pass
        glDepthMask(GL_FALSE);
        skyboxShader.use();
        skyboxShader.setMat4("u_Projection", projection);
        skyboxShader.setMat4("u_View", view);
        skyboxShader.setVec3("u_SkyTop", lighting.skyTopColor);
        skyboxShader.setVec3("u_SkyBottom", lighting.skyBottomColor);
        skyboxCube->draw();
        glDepthMask(GL_TRUE);

        // 2. Standard 3D Scene Pass (Blinn-Phong Lighting & Fog)
        standardShader.use();
        standardShader.setMat4("u_Projection", projection);
        standardShader.setMat4("u_View", view);
        standardShader.setVec3("u_LightDir", lighting.dirLightDir);
        standardShader.setVec3("u_LightColor", lighting.dirLightColor);
        standardShader.setVec3("u_AmbientColor", lighting.ambientColor);
        standardShader.setVec3("u_ViewPos", camera.getPosition());
        standardShader.setVec3("u_FogColor", lighting.fogColor);
        standardShader.setFloat("u_FogNear", lighting.fogNear);
        standardShader.setFloat("u_FogFar", lighting.fogFar);
        standardShader.setFloat("u_Shininess", lighting.shininess);
        standardShader.setFloat("u_SpecularStrength", lighting.specularStrength);
        standardShader.setFloat("u_RimStrength", lighting.rimStrength);
        standardShader.setInt("u_UseTexture", 0);

        // Render World road, scenery, obstacles, collectibles, power-ups
        worldManager.renderRoad(standardShader);
        worldManager.renderEntities(standardShader);

        // Render Disney Characters (Hero & Pursuing Villain)
        player.render(standardShader);
        villain.render(standardShader);

        // 3. 2D Orthographic UI Pass
        auto& ui = UIManager::getInstance();
        ui.begin();

        if (state == GameState::Playing) {
            ObstacleAlert alert = worldManager.getUpcomingObstacleAlert(player.getPosition().z, player.getCurrentLane());
            hud.render(ScoreManager::getInstance().getCurrentScore(),
                       ScoreManager::getInstance().getDistance(),
                       worldManager.getCollectedCount(),
                       ScoreManager::getInstance().getMultiplier(),
                       player.getLives(),
                       villain,
                       worldManager.getCurrentWorld(),
                       worldManager.getActivePowerUpType(),
                       worldManager.getActivePowerUpDuration(),
                       alert,
                       worldManager.getStoryProgressionRatio(ScoreManager::getInstance().getCurrentScore()),
                       worldManager.isTransitioning(),
                       worldManager.getTransitionMessage(),
                       worldManager.hasWarningBanner(),
                       worldManager.getWarningBannerMessage(),
                       worldManager.getWarningBannerColor(),
                       AudioManager::getInstance().isMuted(),
                       showDebug);
        } else if (state == GameState::Paused) {
            float sw = (float)ui.getScreenWidth();
            float sh = (float)ui.getScreenHeight();
            ui.drawRect(0.0f, 0.0f, sw, sh, glm::vec4(0.0f, 0.0f, 0.0f, 0.65f));
            ui.drawText("GAME PAUSED", sw * 0.5f, sh * 0.42f, 3.2f, glm::vec4(1.0f, 0.92f, 0.35f, 1.0f), 1);
            ui.drawText("PRESS [P] OR [SPACE] TO RESUME", sw * 0.5f, sh * 0.52f, 1.8f, glm::vec4(0.85f, 0.90f, 0.95f, 1.0f), 1);
        } else if (state == GameState::WorldSelection) {
            worldSelection.render();
        } else if (state == GameState::MainMenu) {
            mainMenu.render();
        } else if (state == GameState::GameOver) {
            int high = ScoreManager::getInstance().getHighScore(worldManager.getCurrentWorldIndex());
            gameOver.render(ScoreManager::getInstance().getCurrentScore(),
                            ScoreManager::getInstance().getDistance(),
                            worldManager.getCollectedCount(),
                            high,
                            defeatReason,
                            worldManager.getCurrentWorld());
        } else if (state == GameState::HowToPlay) {
            howToPlay.render();
        }

        ui.end();

        window.swapBuffers();
    }

    delete skyboxCube;
    std::cout << "[INFO] Game terminated cleanly." << std::endl;
    return 0;
}
