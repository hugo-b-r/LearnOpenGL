#include "ChunkMeshCreator.h"
#include "Chunk.h"
#include "CubeTexture.h"
#include "Mesh.h"
#include "World.h"
#include "utils.h"
#include <array>
#include <memory>
#include <spdlog/spdlog.h>

constexpr void
ChunkMeshCreator::upFace(int select, float x, float y, float z,
                         std::vector<GLfloat> &current_memory) const {
        auto tmp = std::array<GLfloat, 48>({
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.0f,
            (1.0f + select) * tex_vertical_factor,
            0,
            1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.166667f,
            (0.0f + select) * tex_vertical_factor,
            0,
            1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.166667f,
            (1.0f + select) * tex_vertical_factor,
            0,
            1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.166667f,
            (0.0f + select) * tex_vertical_factor,
            0,
            1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.0f,
            (1.0f + select) * tex_vertical_factor,
            0,
            1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.0f,
            (0.0f + select) * tex_vertical_factor,
            0,
            1,
            0,

        });
        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
}
constexpr void
ChunkMeshCreator::downFace(int select, float x, float y, float z,
                           std::vector<GLfloat> &current_memory) const {
        const auto tmp = std::array<GLfloat, 48>({

            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            1.0f,
            (0.0f + select) * tex_vertical_factor,
            0,
            -1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.833333f,
            (0.0f + select) * tex_vertical_factor,
            0,
            -1,
            0, // Ordre de coins ajusté
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            1.0f,
            (1.0f + select) * tex_vertical_factor,
            0,
            -1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            1.0f,
            (1.0f + select) * tex_vertical_factor,
            0,
            -1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.833333f,
            (0.0f + select) * tex_vertical_factor,
            0,
            -1,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.833333f,
            (1.0f + select) * tex_vertical_factor,
            0,
            -1,
            0,
        });

        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
}
constexpr void
ChunkMeshCreator::leftFace(int select, float x, float y, float z,
                           std::vector<GLfloat> &current_memory) const {
        const auto tmp = std::array<GLfloat, 48>({
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (1.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (1.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (0.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (0.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (0.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (1.0f + select) * tex_vertical_factor,
            -1,
            0,
            0,

        });
        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
};
constexpr void
ChunkMeshCreator::rightFace(int select, float x, float y, float z,
                            std::vector<GLfloat> &current_memory) const {
        const auto tmp = std::array<GLfloat, 48>({
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.833333f,
            (1.0f + select) * tex_vertical_factor,
            1,
            0,
            0, // Ordre de coins ajusté pour l'orientation
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.666667f,
            (0.0f + select) * tex_vertical_factor,
            1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.666667f,
            (1.0f + select) * tex_vertical_factor,
            1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.666667f,
            (0.0f + select) * tex_vertical_factor,
            1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.833333f,
            (1.0f + select) * tex_vertical_factor,
            1,
            0,
            0,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.833333f,
            (0.0f + select) * tex_vertical_factor,
            1,
            0,
            0,
        });
        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
};
constexpr void
ChunkMeshCreator::frontFace(int select, float x, float y, float z,
                            std::vector<GLfloat> &current_memory) const {
        const auto tmp = std::array<GLfloat, 48>({
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.166667f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.333333f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.166667f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f + 1.f) * cube_length,
            0.166667f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            -1,
        });
        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
};
constexpr void
ChunkMeshCreator::rearFace(int select, float x, float y, float z,
                           std::vector<GLfloat> &current_memory) const {
        const auto tmp =  std::array<GLfloat, 48>({
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.666667f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            1, // Ordre de coins inversé pour l'orientation
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            1,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            1,
            (x - (float)CHUNK_WIDTH / 2.f + 1.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.5f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            1,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.666667f,
            (1.0f + select) * tex_vertical_factor,
            0,
            0,
            1,
            (x - (float)CHUNK_WIDTH / 2.f) * cube_width,
            (y - (float)CHUNK_HEIGHT / 2.f + 1.f) * cube_height,
            (z - (float)CHUNK_LENGTH / 2.f) * cube_length,
            0.666667f,
            (0.0f + select) * tex_vertical_factor,
            0,
            0,
            1,

        });
        current_memory.insert(current_memory.end(), tmp.begin(), tmp.end());
};

ChunkMeshCreator::ChunkMeshCreator(Chunk &c, float tex_factor_height, World &w,
                                   Mesh *result_location)
    : m_mesh(result_location), tex_vertical_factor(tex_factor_height), data(c),
      world(w) {
        *result_location = {{}, {}, {}};
}

bool ChunkMeshCreator::shouldMakeFace(glm::ivec3 side_block,
                                      const NeighboringChunks &neighbors,
                                      CubeAtlas block) {
        int x = side_block.x, y = side_block.y, z = side_block.z;
        if (y < 0) {
                // under the sea
                return false;
        } else if (x < CHUNK_WIDTH && x >= 0 && y < CHUNK_HEIGHT &&
                   z < CHUNK_LENGTH && z >= 0) {
                // inside the chunk
                auto neighbor_block = data.getBlockAt(x, y, z);
                switch (neighbor_block) {
                case CubeAtlas::Air:
                        return true;
                case CubeAtlas::Leaves:
                        return true;
                case CubeAtlas::Water:
                        return block != CubeAtlas::Water;
                default:
                        return false;
                }
                // if (block == CubeAtlas::Air ) {
                //     return true;
                // } else {
                //     return false;
                // }
        } else if (y >= CHUNK_HEIGHT) {
                return true;
        } else {
                auto neighbor_block =
                    getFromNeighbors(fromInChunkToGlobalCoordinates(
                                         side_block, data.getChunkPos()),
                                     neighbors);
                switch (neighbor_block) {
                case CubeAtlas::Air:
                        return true;
                case CubeAtlas::Leaves:
                        return true;
                case CubeAtlas::Water:
                        return block != CubeAtlas::Water;
                default:
                        return false;
                }
        }
}

CubeAtlas
ChunkMeshCreator::getFromNeighbors(glm::ivec3 block_pos,
                                   const NeighboringChunks &neighbors) {
        glm::ivec2 diff =
            fromBlockToChunkCoordinates(block_pos) - data.getChunkPos();
        if (diff.x == 1) {
                return neighbors.x_p.get()->getBlockAt(
                    fromGlobalToInChunkCoordinates(block_pos));
        }
        if (diff.x == -1) {
                return neighbors.x_m.get()->getBlockAt(
                    fromGlobalToInChunkCoordinates(block_pos));
        }
        if (diff.y == 1) {
                return neighbors.y_p.get()->getBlockAt(
                    fromGlobalToInChunkCoordinates(block_pos));
        }
        if (diff.y == -1) {
                return neighbors.y_m.get()->getBlockAt(
                    fromGlobalToInChunkCoordinates(block_pos));
        }
        return CubeAtlas::Air;
}

/// Contract : hey give me neighbors bruh
bool ChunkMeshCreator::buildMesh() {
        auto neighbors = world.getChunkNeighbors(data.getChunkPos());
        if (neighbors.has_value()) {
                for (int i = 0; i < CHUNK_WIDTH; i++) {
                        for (int j = 0; j < CHUNK_HEIGHT; j++) {
                                for (int k = 0; k < CHUNK_LENGTH; k++) {
                                        addBlockMesh(i, j, k,
                                                     neighbors.value());
                                }
                        }
                }
        } else {
                return false;
        }
        return true;
}

void ChunkMeshCreator::addBlockMesh(int i, int j, int k,
                                    NeighboringChunks &neighbors) {
        NeighbooringFaces neighboring_faces;
        neighboring_faces.update(i, j, k);
        CubeAtlas block = data.getBlockAt(i, j, k);
        if (block == CubeAtlas::Air) {
                return;
        }

        if (shouldMakeFace(neighboring_faces.up, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                upFace((int)block, (float)i, (float)j, (float)k,
                       m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                //                                temp.begin(), temp.end());
        }

        if (shouldMakeFace(neighboring_faces.down, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                downFace((int)block, (float)i, (float)j, (float)k,
                         m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                //                                temp.begin(), temp.end());
        }
        if (shouldMakeFace(neighboring_faces.left, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                leftFace((int)block, (float)i, (float)j, (float)k,
                         m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                // temp.begin(), temp.end());
        }
        if (shouldMakeFace(neighboring_faces.right, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                rightFace((int)block, (float)i, (float)j, (float)k,
                          m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                // temp.begin(), temp.end());
        }
        if (shouldMakeFace(neighboring_faces.front, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                frontFace((int)block, (float)i, (float)j, (float)k,
                          m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                // temp.begin(), temp.end());
        }
        if (shouldMakeFace(neighboring_faces.rear, neighbors, block)) {
                // std::array<GLfloat, 48> temp =
                rearFace((int)block, (float)i, (float)j, (float)k,
                         m_mesh->vertexPositions);

                // m_mesh->vertexPositions.insert(m_mesh->vertexPositions.end(),
                // temp.begin(), temp.end());
        }
}
