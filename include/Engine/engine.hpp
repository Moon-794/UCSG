#ifndef U_ENGINE
#define U_ENGINE

#include "Engine/input.h"
#include "Engine/Physics/physics.hpp"
#include "Engine/Graphics/renderer.hpp"
#include "Engine/Graphics/window.hpp"
#include "Engine/Graphics/mesh.hpp"
#include "Engine/Debugger/debugger.hpp"
#include "Engine/Time/time_manager.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Engine
{
public:
    Engine();

    void Init();
    void Tick();
    
    std::shared_ptr<InputMap> inputMap;
    std::shared_ptr<Window> window;
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<TimeManager> time;

private:

};

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
static void cursor_position_callback(GLFWwindow* window, double xPos, double yPos);

#endif