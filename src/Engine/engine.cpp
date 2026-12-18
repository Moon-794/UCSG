#include "Engine/engine.hpp"

Engine::Engine()
{
    //Do nothing, init From Game
}

void Engine::Init()
{
    window      = std::make_shared<Window>("Space Game", 2560, 1440);
    renderer    = std::make_unique<Renderer>(window);    
    inputMap    = std::make_shared<InputMap>();
    time        = std::make_unique<TimeManager>();

    glfwSetWindowUserPointer(window->GetGLFWwindow(), reinterpret_cast<void*>(this));
    glfwSetFramebufferSizeCallback(window->GetGLFWwindow(), framebuffer_size_callback);     //This can go in window class
    glfwSetKeyCallback(window->GetGLFWwindow(), key_callback);                              //This can go in window class
    glfwSetCursorPosCallback(window->GetGLFWwindow(), cursor_position_callback);            //This can go in window class, need to cleanup it for general purpose mouse input beforehand
}

void Engine::Tick()
{
    window->Update();
    inputMap->SetKeyDown();
    glfwPollEvents();
    time->ProcessTimers();
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    Engine* engine = reinterpret_cast<Engine*>(glfwGetWindowUserPointer(window));

    if(action == GLFW_RELEASE)
    {
        engine->inputMap->SetKey(key, 0);
        return;
    }//hello

    if(action == GLFW_PRESS)
    {
        engine->inputMap->SetKey(key, 1);
        return;
    }
}

void cursor_position_callback(GLFWwindow* window, double xPos, double yPos)
{
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));

    float xOffset = xPos - engine->renderer->lastMouseX;
    float yOffset = engine->renderer->lastMouseY - yPos;

    const float sensitivity = 0.10f;
    xOffset *= sensitivity;
    yOffset *= sensitivity;

    engine->renderer->camera.transform.Rotate(0.0f, xOffset, 0.0f);
    engine->renderer->camera.transform.Rotate(yOffset, 0.0f, 0.0f);

    glm::vec3 camRotation = engine->renderer->camera.transform.GetRotation();

    if(camRotation.y > 89.0f)
        engine->renderer->camera.transform.SetRotation(89.0f, camRotation.y, camRotation.z);
    if(camRotation.y < -89.0f)
        engine->renderer->camera.transform.SetRotation(-89.0f, camRotation.y, camRotation.z);

    engine->renderer->lastMouseX = xPos;
    engine->renderer->lastMouseY = yPos;
}