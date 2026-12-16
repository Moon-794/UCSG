#include "Engine/Graphics/window.hpp"

//Create Window
Window::Window(const char* name, const int& width, const int& height)
{
    if(InitialiseGLFW() != 0)
    {
        std::cout << "Error: Failed to initialise GLFW.\n";
        return;
    }
    
    //Create GLFW Window object
    window = glfwCreateWindow(width, height, name, nullptr, nullptr);
    if(window == nullptr)
    {
        std::cout << "Error: Failed to Create GLFW window.\n";
        return;
    }
}

GLFWwindow* Window::GetGLFWwindow()
{
    return window;
}

int Window::InitialiseGLFW()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, APPLICATION_GL_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, APPLICATION_GL_VERSION_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    return 0;
}

glm::ivec2 Window::GetWindowSize()
{
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    return glm::ivec2(width, height);
}

int Window::GetWidth()
{
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    return width;
}

int Window::GetHeight()
{
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    return height;
}

void Window::Update()
{
    shouldWindowClose = glfwWindowShouldClose(window);
}