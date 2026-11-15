#include "Game/voxel.hpp"

Voxel::Voxel()
{
    for (size_t i = 0; i < size; i++)
    {
        for (size_t j = 0; j < size; j++)
        {
            for (size_t k = 0; k < size; k++)
            {
                data[i][j][k] = 1;
            }
        }
    }
    
}