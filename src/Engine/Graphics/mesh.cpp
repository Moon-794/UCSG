#include "Engine/Graphics/mesh.hpp"

void Mesh::Init()
{
    //vertices and indices are empty at this point, they must be updated at least once
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void Mesh::UpdateBuffers()
{
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
}

//Loop through each voxel and slap a face on each exposed side.
Mesh BuildVoxelMesh(Mesh& mesh, const Voxel& voxel)
{
    mesh.vertices.clear();
    mesh.indices.clear();
    
    int size = voxel.size;
    float vSize = 1.0f / voxel.size;

    for (int x = 0; x < size; x++)
    {
        for (int y = 0; y < size; y++)
        {
            for (int z = 0; z < size; z++)
            {
                float a = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX));
                float b = static_cast <float> (rand()) / (static_cast <float> (RAND_MAX));

                //Top Faces
                if(voxel.data[x][y][z] == 1 && (y + 1 == 16 || voxel.data[x][y + 1][z] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    
                    mesh.indices.insert(mesh.indices.end(), {k, k + 1, k + 2, k + 1, k, k + 3});
                }
                
                //Bottom Faces
                if(voxel.data[x][y][z] == 1 && (y == 0 || voxel.data[x][y - 1][z] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    
                    mesh.indices.insert(mesh.indices.end(), {k + 2, k + 1, k, k + 3, k, k + 1});
                }

                if(voxel.data[x][y][z] == 1 && (x == 0 || voxel.data[x - 1][y][z] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});

                    mesh.indices.insert(mesh.indices.end(), {k + 2, k + 3, k, k + 3, k + 1, k});
                }

                if(voxel.data[x][y][z] == 1 && (x == 15 || voxel.data[x + 1][y][z] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});

                    mesh.indices.insert(mesh.indices.end(), {k, k + 3, k + 2, k, k + 1, k + 3});
                }

                //Near/far faces
                if(voxel.data[x][y][z] == 1 && (z == 0 || voxel.data[x][y][z - 1] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 0.0f) * vSize, a, b});

                    mesh.indices.insert(mesh.indices.end(), {k, k + 3, k + 2, k, k + 1, k + 3});
                }

                if(voxel.data[x][y][z] == 1 && (z == 15  || voxel.data[x][y][z + 1] == 0))
                {
                    unsigned int k = mesh.vertices.size() / 5;

                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 0.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 0.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});
                    mesh.vertices.insert(mesh.vertices.end(), {(x + 1.0f) * vSize, (y + 1.0f) * vSize, (z + 1.0f) * vSize, a, b});

                    mesh.indices.insert(mesh.indices.end(), {k + 2, k + 3, k, k + 3, k + 1, k});
                }
            }
        }
    }
    
    mesh.UpdateBuffers();

    return mesh;
}