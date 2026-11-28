#ifndef U_GAME
#define U_GAME

#include "Engine/engine.hpp"
#include "Game/game.hpp"
#include "Game/world.hpp"
#include "Game/asteroid.hpp"
#include "Game/voxel.hpp"

#include "unistd.h"
#include <iostream>
#include <array>
#include <thread>
#include <chrono>
#include <algorithm>

struct PlayerStats
{
    int ironAmount = 0;
    int copperAmount = 0;
};

enum MoveState
{
    premove,
    moving,
    none
};

class Game
{
public:
    Game();
    void QuitGame();        //Close down the application

private:

    void Init();                    //Initial setup
    void Run();                     //Main loop, checks for closed status
    void Tick();                    //Main update function to tick along current GameState
    void HandleWallCollisions();    //Handle iminent player collisions with level geometry
    void Render();                  //Draw a scene based on gamestate - The program should work fine with this disabled
    void EndFrame();                //Update GetInputDown, amongst possible other things in the future

    void InitMoveTransition();
    void MoveTransition();
    void EndMoveTransition();

    void DrawDebugMenu();

    bool isRunning = true;
    Engine engine;

    int counter = 0;

    //Player stuff
    float playerWidth = 0.80f;
    float playerHeight = 1.5f;
    Transform playerTransform;
    glm::vec3 playerVelocity;
    PlayerStats stats;

    //Ship stuff
    bool shipMove = true;
    bool transitioning = false;
    MoveState moveState;
    glm::vec3 initialPos = glm::vec3(0);

    //World stuff
    std::vector<Asteroid> asteroids;
    World world;

    //Voxel Stuff
    Voxel voxel;
    Mesh voxelMesh;

    void ChipVoxel(bool chip);

    //Debugger stuff
    Debugger debugger;
    DebuggerInfo debugInfo;

    //Timers
    std::shared_ptr<Timer> moveTimer;
};

#endif
