#include "Game/game.hpp"

Game::Game()
{
    Init();
}

void Game::Init()
{
    engine.Init();

    //Setup Asteroids
    for (size_t i = 0; i < 900; i++)
    {
        Asteroid a;
        float x = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/300.0f));
        float y = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/300.0f));
        float z = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/300.0f));

        float type = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/30.0f));

        if(type > 15.0f)
            a.materialType = "iron";
        else
            a.materialType = "copper";

        a.transform.SetPosition(x - 150, y - 150, z - 150);
        asteroids.push_back(a);
    }

    world.Init();
    engine.renderer->UpdateShipMesh(world);

    engine.renderer->camera.transform.SetPosition(3, 2, 3);
    playerTransform.SetPosition(3, 0, 3);

    debugger.InitImGUI(engine.renderer->window);

    moveTimer = engine.time->AddTimer("Test", 60, [this]() { EndMoveTransition(); }, false, false);

    voxelMesh.Init();
    BuildVoxelMesh(voxelMesh, voxel);

    Run();
}

void Game::Run()
{
    while(engine.renderer->windowCloseRequest == false)
    {
        auto frameStart = std::chrono::high_resolution_clock::now();

        engine.Tick();
        Tick();
        Render();

        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart);
        auto timeLeft = std::chrono::microseconds(16670) - frameDuration;

        while (std::chrono::high_resolution_clock::now() < frameEnd + timeLeft) 
        {
            // Just spinning
        }
    }

    QuitGame();
}

void Game::Tick()
{   
    Transform& cameraTransform = engine.renderer->camera.transform;
    glm::vec3 camForward = cameraTransform.Forward();

    if(transitioning)
    {
        MoveTransition();
        return;
    }

    //If moving within the ship, dont move exactly the direction we're facing, just the XZ components of it
    if(shipMove)
    {
        camForward.y = 0.0f;
    }

    float movespeed = 0.075f;
    playerVelocity = glm::vec3(0.0f, 0.0f, 0.0f);

    //Player controls
    if(engine.inputMap->GetKey(GLFW_KEY_W))
        playerVelocity += camForward;
    
    if(engine.inputMap->GetKey(GLFW_KEY_S))
        playerVelocity -= camForward;

    if(engine.inputMap->GetKey(GLFW_KEY_A))
        playerVelocity += cameraTransform.Right();
    
    if(engine.inputMap->GetKey(GLFW_KEY_D))
        playerVelocity -= cameraTransform.Right();
    
    if(glm::length(playerVelocity) > movespeed && glm::length(playerVelocity) != 0)
    {
        playerVelocity = glm::normalize(playerVelocity) * movespeed;
    }

    if(engine.inputMap->GetKeyDown(GLFW_KEY_E))
    {
        ChipVoxel();
    }

    HandleWallCollisions();
    
    //Update player based on velocity
    playerTransform.Translate(playerVelocity);
    glm::vec3 camPos = playerTransform.GetPosition() + glm::vec3(0.0f, playerHeight, 0.0f);
    cameraTransform.SetPosition(camPos.x, camPos.y, camPos.z);

    AABB doorAABB;
    doorAABB.min = glm::vec3(4.0f, 0.0f, 0.0f);
    doorAABB.max = glm::vec3(5.0f, 4.0f, 0.0f);

    glm::vec3 hitPos;
    glm::vec3 normal;
    float time;

    if(Physics::Raycast(cameraTransform.GetPosition(), cameraTransform.Forward(), 3.0f, doorAABB.min, doorAABB.max, hitPos, normal, time))
    {
        engine.renderer->DrawAABB(doorAABB, glm::vec3(0.0f));
        if(engine.inputMap->GetKey(GLFW_KEY_SPACE))
            InitMoveTransition();
    }
        
}

void Game::InitMoveTransition()
{
    shipMove = !shipMove;

    transitioning = true;
    moveState = MoveState::premove;
    initialPos = playerTransform.GetPosition();

    moveTimer->Reset();
    moveTimer->Enable();
}

void Game::MoveTransition()
{
    glm::vec3 origin = glm::vec3(0);
    glm::vec3 target = glm::vec3(0);
    glm::vec3 camPos;

    if(shipMove)
    {
        origin = glm::vec3(4.5f, 0.0f, -1.0f);
        target = glm::vec3(4.5f, 0.0f, 1.0f);
    }
    else
    {
        origin = glm::vec3(4.5f, 0.0f, 1.0f);
        target = glm::vec3(4.5f, 0.0f, -1.0f);
    }

    switch (moveState)
    {
    case MoveState::premove:
    {
        float t = moveTimer->GetProgress();
        glm::vec3 newPos = glm::mix(initialPos, origin, glm::smoothstep(0.0f, 1.0f, 2 * t));
        playerTransform.SetPosition(newPos.x, newPos.y, newPos.z);
        camPos = playerTransform.GetPosition() + glm::vec3(0.0f, playerHeight, 0.0f);
        engine.renderer->camera.transform.SetPosition(camPos.x, camPos.y, camPos.z);

        if(t >= 0.5f)
        {
            moveTimer->Reset();
            moveTimer->Enable();
            moveState = MoveState::moving;
        }
    }
    break;
    
    case MoveState::moving:
    {
        float t = moveTimer->GetProgress();
        glm::vec3 newPos = glm::mix(origin, target, glm::smoothstep(0.0f, 1.0f, t));

        playerTransform.SetPosition(newPos.x, newPos.y, newPos.z);
        camPos = playerTransform.GetPosition() + glm::vec3(0.0f, playerHeight, 0.0f);
        engine.renderer->camera.transform.SetPosition(camPos.x, camPos.y, camPos.z);
        if(t >= 1.0f)
            EndMoveTransition();
    }
    break;
    
    case MoveState::none:
        break;
    }
}

void Game::EndMoveTransition()
{
    transitioning = false;
    moveState = MoveState::none;
    moveTimer->Reset();
    moveTimer->Disable();
}

void Game::HandleWallCollisions()
{
    if(glm::length(playerVelocity) == 0)
    {
        return;
    }

    std::vector<AABB> candidates;
    glm::vec3 rounded = glm::floor(playerTransform.GetPosition());
    glm::vec3 pPos = playerTransform.GetPosition();
    glm::vec3 pExt = glm::vec3(playerWidth / 2.0f, (playerHeight) / 2.0f, playerWidth / 2.0f);

    //Get all the data
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            if(rounded.x + i >= 0 && rounded.x + i < 32)
            {
                if(rounded.z + j >= 0 && rounded.z + j < 32)
                {
                    TileType type = world.shipGrid[rounded.x + i][rounded.z + j];
                    if(type == TileType::ship || type == TileType::door)
                    {
                        int x = rounded.x + i;
                        int z = rounded.z + j;
                        glm::vec3 tilePos = glm::vec3(rounded.x + i, 0.0f, rounded.z + j);

                        //Left Wall check
                        if(rounded.x + i - 1 < 0 || world.shipGrid[rounded.x + i - 1][rounded.z + j] == TileType::empty)
                        {
                            AABB planeLeft;
                            planeLeft.min = glm::vec3(x, 0.0f, z) - pExt;
                            planeLeft.max = glm::vec3(x, 4.0f, z + 1) + pExt;
                            candidates.push_back(planeLeft);
                        }

                        //Right Wall Check
                        if(x + 1 < 32 && world.shipGrid[x + 1][z] == TileType::empty)
                        {
                            AABB planeRight;
                            planeRight.min = glm::vec3(x + 1, 0.0f, z) - pExt;
                            planeRight.max = glm::vec3(x + 1, 4.0f, z + 1) + pExt;
                            candidates.push_back(planeRight);
                        }

                        //Back Wall Check
                        if(z - 1 < 0 || world.shipGrid[x][z - 1] == TileType::empty)
                        {
                            AABB planeBack;
                            planeBack.min = glm::vec3(x, 0.0f, z) - pExt;
                            planeBack.max = glm::vec3(x + 1, 4.0f, z) + pExt;
                            candidates.push_back(planeBack);
                        }

                        //Forward Wall Check
                        if(z + 1 < 32 && world.shipGrid[x][z + 1] == TileType::empty)
                        {
                            AABB planeForward;
                            planeForward.min = glm::vec3(x, 0.0f, z + 1) - pExt;
                            planeForward.max = glm::vec3(x + 1, 4.0f, z + 1) + pExt;
                            candidates.push_back(planeForward);
                        }

                        if(shipMove == false)
                        {
                            AABB planeCeiling;
                            planeCeiling.min = glm::vec3(x, 4.0f, z) - pExt;
                            planeCeiling.max = glm::vec3(x + 1, 4.0f, z + 1) + pExt;
                            candidates.push_back(planeCeiling);

                            AABB planeFloor;
                            planeFloor.min = glm::vec3(x, 0.0f, z) - pExt;
                            planeFloor.max = glm::vec3(x + 1, 0.0f, z + 1) + pExt;
                            candidates.push_back(planeFloor);
                        }
                    }
                }
            }
        }
    }

    //Asteroids
    for (size_t i = 0; i < 900; i++)
    {
        glm::vec3 aPos = asteroids[i].transform.GetPosition();
        if(glm::length2(aPos - playerTransform.GetPosition()) < 100)
        {
            AABB asteroidAABB;
            asteroidAABB.min = aPos - pExt;
            asteroidAABB.max = aPos + glm::vec3(1) + pExt;
            candidates.push_back(asteroidAABB);

            engine.renderer->DrawAABB(asteroidAABB, glm::vec3(1));
        }
    }
    
    //ALL candidates retrieved
    //C = MAX_COLLISIONS
    
    for (size_t C = 0; C < MAX_COLLISIONS; C++)
    {
        float shortest = 100000;
        Physics::CollisionData cData;
        cData.normal = glm::vec3(0, 0, 0);
        cData.time = 100000;
        cData.hitPos = glm::vec3(0, 0, 0);

        if(candidates.size() == 0)
        {
            break;
        }

        glm::vec3 origin = playerTransform.GetPosition();
        origin.y += playerHeight / 2.0f;

        for (size_t i = 0; i < candidates.size(); i++)
        {
            glm::vec3 hit;
            glm::vec3 normal;
            float time;

            AABB candidate = candidates[i];
            if(Physics::Raycast(origin, playerVelocity, glm::length(playerVelocity), candidate.min, candidate.max, hit, normal, time))
            {
                if(time < shortest)
                {
                    shortest = time;
                    cData.time = time;
                    cData.hitPos = hit;
                    cData.hitPos.y -= playerHeight / 2.0f;
                    cData.normal = normal;
                }
            }
        }

        if(cData.time == 100000)
        {
            break;
        }
    
        //Ok we have our shortest hit, resolve
        cData.hitPos += cData.normal * 0.001f;
        playerTransform.SetPosition(cData.hitPos.x, cData.hitPos.y, cData.hitPos.z);

        float velocityIntoSurface = glm::dot(playerVelocity, cData.normal);

        if (velocityIntoSurface < 0.0f)
        {
            glm::vec3 resolve = (cData.normal) * velocityIntoSurface;
            playerVelocity -= resolve;

            if(glm::length(playerVelocity) > 0.075)
            {
                playerVelocity = glm::normalize(playerVelocity) * 0.075f;
            }
        }
    }
}

void Game::Render()
{
    engine.renderer->Clear();

    for (size_t i = 0; i < asteroids.size(); i++)
    {   
        engine.renderer->DrawAsteroid(asteroids[i]);
    }

    engine.renderer->DrawShip();
    engine.renderer->DrawMesh(voxelMesh, glm::vec3(2, 0, 5));

    DrawDebugMenu();

    engine.renderer->FlushLines();

    engine.renderer->SwapBuffers();
}

void Game::EndFrame()
{
    engine.inputMap->SetKeyDown();
}

void Game::DrawDebugMenu()
{
    debugInfo.playerTransform = &playerTransform;
    debugger.Draw(*engine.renderer, debugInfo);
}

void Game::QuitGame()
{
    glfwTerminate();
    exit(0);
}

void Game::ChipVoxel()
{
    glm::vec3 position = glm::vec3(2, 0, 5);
    AABB aabb;
    aabb.min = position;
    aabb.max = position + glm::vec3(1);

    glm::vec3 hitPos;
    glm::vec3 hitnormal;
    float time;

    if(Physics::Raycast(engine.renderer->camera.transform.GetPosition(), engine.renderer->camera.transform.Forward(), 3.0f, aabb.min, aabb.max, hitPos, hitnormal, time))
    {
        float hitX = hitPos.x - position.x - (hitnormal.x * 0.03125f);
        float hitY = hitPos.y - position.y - (hitnormal.y * 0.03125f);
        float hitZ = hitPos.z - position.z - (hitnormal.z * 0.03125f);

        int x = glm::floor(hitX * 16);
        int y = glm::floor(hitY * 16);
        int z = glm::floor(hitZ * 16);

        if(voxel.data[x][y][z] == 1)
        {
            voxel.data[x][y][z] = 0;
            BuildVoxelMesh(voxelMesh, voxel);
        }
    }
}
