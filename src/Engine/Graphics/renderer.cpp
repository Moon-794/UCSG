#include "Engine/Graphics/renderer.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string_view>

void framebuffer_size_callback(GLFWwindow* window, int width, int height) // This can be moved into the window class
{
    glViewport(0, 0, width, height);
}

unsigned int CreateCubeVAO()
{
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);   
    glBufferData(GL_ARRAY_BUFFER, sizeof(MeshConstants::cubeVertices), MeshConstants::cubeVertices, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(MeshConstants::cubeIndices), MeshConstants::cubeIndices, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    return VAO;
}

unsigned int CreateQuadVAO()
{
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);   
    glBufferData(GL_ARRAY_BUFFER, sizeof(MeshConstants::vertices), MeshConstants::vertices, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(MeshConstants::indices), MeshConstants::indices, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    return VAO;
}

Renderer::Renderer(std::shared_ptr<Window> _window)
{
    //Create window and associate it with the render context
    window = _window;
    glfwMakeContextCurrent(window->GetGLFWwindow());
    LoadGlad();

    SetViewport(window->GetWindowSize());

    glEnable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   
    glFrontFace(GL_CCW); 

    glLineWidth(3.0f);
    SetClearColor(0.1f, 0.1f, 0.1f, 0.1f);

    cubeVAO = CreateCubeVAO();
    quadVAO = CreateQuadVAO();
    CreateLineBuffers();

    //Init camera stuff
    camera.SetFOV(80.0f);
    camera.SetAspectRatio((float)window->GetWidth()/(float)window->GetHeight());

    //Init AssetManager
    assetManager = std::make_unique<AssetManager>();

    shipMesh.Init();
}

void Renderer::SetViewport(glm::ivec2 dimensions)
{
    glViewport(0, 0, dimensions.x, dimensions.y);
}

//Load glad after initialising the window associated with the renderer
void Renderer::LoadGlad()
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
    }
}

void Renderer::SetVSync(VSYNC_MODE mode)
{
    glfwSwapInterval(mode);
}

//Swap render buffers and output result to the screen, block cpu until all rendering commands are finished
void Renderer::SwapBuffers()
{
    glfwSwapBuffers(window->GetGLFWwindow());
    glFinish();
}

//Set the clear colour, no effect if a skybox is present
void Renderer::SetClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b,a);
}

//Clear color and depth channels
void Renderer::Clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::DrawAsteroid(const Asteroid& a)
{
    if(!a.isActive)
        return;

    glUseProgram(assetManager->GetShader("base")->ID);

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    //Base uniforms, different shaders will likely have different uniforms
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::mat4(1.0f);

    Transform cameraTransform = camera.transform;
    glm::vec3 cameraPos = cameraTransform.GetPosition();
    glm::vec3 cameraForward = cameraTransform.Forward();
    view = glm::lookAtLH(cameraPos, cameraPos + cameraForward, cameraTransform.Up());

    //These correspond to the grid
    model = glm::translate(model, a.transform.GetPosition());
    model = glm::scale(model, glm::vec3(1, 1, 1));

    assetManager->GetShader("base")->setMat4("projection", camera.GetProjection());
    assetManager->GetShader("base")->setMat4("view", view);
    assetManager->GetShader("base")->setMat4("model", model);

    glm::vec3 color = glm::vec3(0.0f, 0.0f, 0.0f);

    if(a.materialType == "iron")
        color = glm::vec3(51.0f/255.0f, 163.0f/255.0f, 232.0f/255.0f);
    else
        color = glm::vec3(230.0f/255.0f, 78.0f/255.0f, 14.0f/255.0f);
    
    assetManager->GetShader("base")->setVec3("inputColor", color);

    glBindVertexArray(cubeVAO);
    glActiveTexture(GL_TEXTURE0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    glDisable(GL_POLYGON_OFFSET_FILL);
}

void Renderer::DrawDebugCube(glm::vec3 position, glm::vec3 scale, glm::vec3 color)
{
    glUseProgram(assetManager->GetShader("base")->ID);

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    //Base uniforms, different shaders will likely have different uniforms
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::mat4(1.0f);

    Transform cameraTransform = camera.transform;
    glm::vec3 cameraPos = cameraTransform.GetPosition();
    glm::vec3 cameraForward = cameraTransform.Forward();
    view = glm::lookAtLH(cameraPos, cameraPos + cameraForward, cameraTransform.Up());

    //These correspond to the grid
    model = glm::translate(model, position);
    model = glm::scale(model, scale);

    assetManager->GetShader("base")->setMat4("projection", camera.GetProjection());
    assetManager->GetShader("base")->setMat4("model", model);
    assetManager->GetShader("base")->setMat4("view", view);

    assetManager->GetShader("base")->setVec3("inputColor", color);

    glBindVertexArray(cubeVAO);
    glActiveTexture(GL_TEXTURE0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    glDisable(GL_POLYGON_OFFSET_FILL);
}

void Renderer::UpdateShipMesh(World& world)
{
    shipMesh.vertices.clear();
    shipMesh.indices.clear();

    for (size_t i = 0; i < world.ROWS; i++)
    {
        for (size_t j = 0; j < world.COLS; j++)
        {
            if(world.shipGrid[i][j] == TileType::ship || world.shipGrid[i][j] == TileType::door)
            {
                // Floor and roof mesh
                unsigned int k = shipMesh.vertices.size() / 5;

                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 0.0f, j + 0.0f,    0.00f, 0.00f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 0.0f, j + 1.0f,    0.25f, 0.25f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 0.0f, j + 1.0f,    0.00f, 0.25f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 0.0f, j + 0.0f,    0.25f, 0.00f});
                
                shipMesh.indices.insert(shipMesh.indices.end(), {k, k + 1, k + 2, k + 1, k, k + 3});
                k = shipMesh.vertices.size() / 5;

                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 4.0f, j + 0.0f,    0.25f, 0.00f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 4.0f, j + 1.0f,    0.00f, 0.25f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 4.0f, j + 1.0f,    0.25f, 0.25f});
                shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 4.0f, j + 0.0f,    0.00f, 0.00f});
                shipMesh.indices.insert(shipMesh.indices.end(), {k + 2, k + 1, k, k + 3, k, k + 1});

                //~-------------- WALLS -------------
                float rowRight = (i + 1) < world.ROWS ? i + 1 : world.ROWS - 1;

                float colDown = (j - 1) >= 0 ? j - 1: 0;
                float colUp = (j + 1) < world.COLS ? j + 1 : world.COLS - 1;

                if(i == 0 || world.shipGrid[i - 1][j] == TileType::empty)
                {
                    k = shipMesh.vertices.size() / 5;

                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i, 0.0f, j + 0.0f,    0.25f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i, 0.0f, j + 1.0f,    0.50f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i, 4.0f, j + 0.0f,    0.25f, 1.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i, 4.0f, j + 1.0f,    0.50f, 1.00f});
                    shipMesh.indices.insert(shipMesh.indices.end(), {k, k + 3, k + 2, k, k + 1, k + 3});
                }
                
                if(i == world.ROWS - 1 || world.shipGrid[i + 1][j] == TileType::empty)
                {
                    k = shipMesh.vertices.size() / 5;

                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i + 1, 0.0f, j + 0.0f,    0.50f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i + 1, 0.0f, j + 1.0f,    0.25f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i + 1, 4.0f, j + 0.0f,    0.50f, 1.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {(float)i + 1, 4.0f, j + 1.0f,    0.25f, 1.00f});
                    shipMesh.indices.insert(shipMesh.indices.end(), {k + 2, k + 3, k, k + 3, k + 1, k});
                }
                
                if(j == 0 || world.shipGrid[i][j - 1] == TileType::empty)
                {
                    float UVoffset = 0.0f;
                    if(j == 0 && world.shipGrid[i][j] == TileType::door)
                        UVoffset = 0.25f;

                    k = shipMesh.vertices.size() / 5;

                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 0.0f, j + 0.0f,    0.50f + UVoffset, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 0.0f, j + 0.0f,    0.25f + UVoffset, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 4.0f, j + 0.0f,    0.50f + UVoffset, 1.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 4.0f, j + 0.0f,    0.25f + UVoffset, 1.00f});
                    shipMesh.indices.insert(shipMesh.indices.end(), {k + 2, k + 3, k, k + 3, k + 1, k});
                }

                if(j == world.COLS - 1 || world.shipGrid[i][j + 1] == TileType::empty)
                {
                    k = shipMesh.vertices.size() / 5;

                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 0.0f, j + 1.0f,    0.25f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 0.0f, j + 1.0f,    0.50f, 0.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 0.0f, 4.0f, j + 1.0f,    0.25f, 1.00f});
                    shipMesh.vertices.insert(shipMesh.vertices.end(), {i + 1.0f, 4.0f, j + 1.0f,    0.50f, 1.00f});
                    shipMesh.indices.insert(shipMesh.indices.end(), {k, k + 3, k + 2, k, k + 1, k + 3});
                }
            }
            
        }
        
    }

    shipMesh.UpdateBuffers();
}

void Renderer::DrawShip()
{
    glUseProgram(assetManager->GetShader("area")->ID);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    //Base uniforms, different shaders will likely have different uniforms
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::mat4(1.0f);

    Transform cameraTransform = camera.transform;
    glm::vec3 cameraPos = cameraTransform.GetPosition();
    glm::vec3 cameraForward = cameraTransform.Forward();
    view = glm::lookAtLH(cameraPos, cameraPos + cameraForward, cameraTransform.Up());

    //These correspond to the grid
    model = glm::translate(model, glm::vec3(0, 0, 0));
    model = glm::scale(model, glm::vec3(1, 1, 1));

    assetManager->GetShader("area")->setMat4("projection", camera.GetProjection());
    assetManager->GetShader("area")->setMat4("model", model);
    assetManager->GetShader("area")->setMat4("view", view);

    assetManager->GetShader("area")->setVec3("inputColor", glm::vec3(1.0f, 1.0f, 1.0f));
    unsigned int texID = assetManager->GetTexture("Textures");
    glBindVertexArray(shipMesh.VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texID);
    glPolygonMode(GL_FRONT, GL_FILL);
    glDrawElements(GL_TRIANGLES, 32 * 32 * 6 * 2 * 4, GL_UNSIGNED_INT, 0);

    glDisable(GL_POLYGON_OFFSET_FILL);
}

void Renderer::DrawMesh(const Mesh& mesh, const glm::vec3& position)
{
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glUseProgram(assetManager->GetShader("voxel")->ID);

    //Base uniforms, different shaders will likely have different uniforms
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = glm::mat4(1.0f);

    Transform cameraTransform = camera.transform;
    glm::vec3 cameraPos = cameraTransform.GetPosition();
    glm::vec3 cameraForward = cameraTransform.Forward();
    view = glm::lookAtLH(cameraPos, cameraPos + cameraForward, cameraTransform.Up());

    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(1, 1, 1));

    assetManager->GetShader("voxel")->setMat4("projection", camera.GetProjection());
    assetManager->GetShader("voxel")->setMat4("model", model);
    assetManager->GetShader("voxel")->setMat4("view", view);

    glBindVertexArray(mesh.VAO);
    glActiveTexture(GL_TEXTURE0);
    //glBindTexture(GL_TEXTURE_2D, 0);
    glPolygonMode(GL_FRONT, GL_FILL);
    glDrawElements(GL_TRIANGLES, mesh.vertices.size(), GL_UNSIGNED_INT, 0);

    glDisable(GL_CULL_FACE);
}

void Renderer::DrawImage()
{
    glUseProgram(assetManager->GetShader("sprite")->ID);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    //Base uniforms, different shaders will likely have different uniforms
    glm::mat4 model = glm::mat4(1.0f);
    
    glm::mat4 projection = glm::ortho(0.0f, (float)window->GetWidth(), (float)window->GetHeight(), 0.0f);

    //These correspond to the grid
    model = glm::translate(model, glm::vec3(glm::round((float)window->GetWidth() / 2), glm::round((float)window->GetHeight() / 2), 0));
    model = glm::scale(model, glm::vec3(12.0f, 12.0f, 1));

    assetManager->GetShader("sprite")->setMat4("model", model);
    assetManager->GetShader("sprite")->setMat4("projection", projection);
    assetManager->GetShader("sprite")->setInt("tex", 0);

    unsigned int texID = assetManager->GetTexture("crosshair");
    glBindVertexArray(quadVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texID);
    glPolygonMode(GL_FRONT, GL_FILL);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glDisable(GL_POLYGON_OFFSET_FILL);
}
