#ifndef U_RENDERER
#define U_RENDERER

#include "Third_Party/glad/glad.h"
#include "GLFW/glfw3.h"

#include <GL/gl.h>
#include <string>
#include <vector>
#include "stdbool.h"

#include "Engine/Graphics/mesh.hpp"
#include "Engine/Graphics/sprite.hpp"
#include "Engine/Graphics/shader.hpp"
#include "Engine/Graphics/camera.hpp"
#include "Engine/Graphics/asset_manager.hpp"
#include "Engine/Graphics/window.hpp"
#include "Engine/Physics/AABB.hpp"

#include "Engine/UI/UI_element.hpp"

#include "Game/asteroid.hpp"
#include "Game/world.hpp"

enum VSYNC_MODE
{
    OFF,
    ON
};

struct Vertex
{
    glm::vec3 position;
    glm::vec3 color;
};

class Renderer
{
public:
    Renderer(std::shared_ptr<Window> _window);

    Camera camera;
    std::shared_ptr<Window> window;
    std::unique_ptr<AssetManager> assetManager;

    void SwapBuffers();
    void Clear();
    void SetVSync(VSYNC_MODE mode);
    void SetViewport(glm::ivec2 dimensions);
    void SetClearColor(float r, float g, float b, float a);

    void DrawAsteroid(const Asteroid& asteroid);
    void DrawDebugCube(glm::vec3 position, glm::vec3 scale, glm::vec3 color);
    void DrawShip();
    void DrawMesh(const Mesh& mesh, const glm::vec3& position);
    void DrawImage();

    //~ line_renderer.cpp
    void DrawLine(glm::vec3 a, glm::vec3 b, glm::vec3 lineColor);
    void DrawAABB(const AABB& aabb, glm::vec3 color);
    void CreateLineBuffers();
    void FlushLines();

    void UpdateShipMesh(World& world);

    //This stuff can eventually go away or somewhere else
    unsigned int quadVAO;
    unsigned int cubeVAO;
    unsigned int linesVAO = 0;
    unsigned int linesVBO = 0;

    Mesh shipMesh;

    float lastMouseX = 1080;
    float lastMouseY = 720;

private:
    void LoadGlad();
    std::vector<Vertex> lineVertices;
};

unsigned int CreateCubeVAO();

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
static void cursor_position_callback(GLFWwindow* window, double xPos, double yPos);

#endif