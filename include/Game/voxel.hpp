#ifndef U_VOXEL
#define U_VOXEL

#include "Engine/Graphics/mesh.hpp"
#include <array>

struct Voxel
{    
    Voxel();

    //Number of bits along each dimension
    const static int size = 16;
    std::array<std::array<std::array<int, size>, size>, size> data;
};

//Return 1 if a float is position, -1 if its negative
inline int getsign(const float f) 
{ 
    return 1 - (int)(((unsigned int&)f) >> 31) * 2; 
}

// returns the sign of each direction in the vector
inline glm::vec3 sign_of_dir(const glm::vec3& v) 
{
    return glm::vec3(getsign(v.x), getsign(v.y), getsign(v.z));
}

#endif