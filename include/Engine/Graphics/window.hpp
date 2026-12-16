#ifndef U_WINDOW
#define U_WINDOW

#include "GLFW/glfw3.h"
#include <glm/glm.hpp>
#include "stdbool.h"

#include <string>
#include <iostream>

#define APPLICATION_GL_VERSION_MAJOR 4
#define APPLICATION_GL_VERSION_MINOR 6

class Window
{
public:
    Window(const char* name, const int& width, const int& height);
    
    //Mainly just checking if the window has been requested to close
    void Update();

    //Window specific values
    glm::vec2 GetMouseCoords();
    glm::ivec2 GetWindowSize();

    int GetWidth();
    int GetHeight();

    //Get Aspect Ratio perhaps?

    //For renderer commands
    GLFWwindow* GetGLFWwindow();

    //GLFW Object Cleanup
    void Close();
        
    //Checks every engine tick if the window should close, engine handles closing
    bool shouldWindowClose = false;

private:
    //Initialisation Functions
    int CreateWindow();
    int InitialiseGLFW();

    //Base window object
    GLFWwindow* window;
};

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
static void cursor_position_callback(GLFWwindow* window, double xPos, double yPos);

#endif