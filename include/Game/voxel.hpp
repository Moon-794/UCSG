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

#endif