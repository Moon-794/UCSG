#ifndef U_RECT
#define U_RECT

#include <glm/glm.hpp>

struct Rect
{
    glm::vec2 position = glm::vec2(0, 0);
    glm::vec2 size = glm::vec2(1.0f, 1.0f);
};

#endif