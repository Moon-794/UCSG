#ifndef U_MESH
#define U_MESH

#include <Third_Party/glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <iostream>

// Game Side
#include "Game/voxel.hpp"
class Voxel;

class Mesh
{
public:
    
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    void Init();
    void UpdateBuffers();

    unsigned int VAO, VBO, EBO;
    unsigned int textureID = 0;
};

Mesh BuildVoxelMesh(Mesh& mesh, const Voxel& voxel);

#endif