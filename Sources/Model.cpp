#include "Model.h"

#include <vector>

#include "CubeTexture.h"
#include "Mesh.h"
#include "utils.h"
#include <spdlog/spdlog.h>

Model::Model(Mesh *mesh) : mesh(mesh) {}

Model::~Model() {}

void Model::deallocateGpuMemory() {

        if (ebo_generated) {
                glDeleteBuffers(1, &m_EBO);
                ebo_generated = false;
        }

        if (vao_generation) {
                glDeleteVertexArrays(1, &m_VAO);
                vao_generation = false;
        }

        if (vbo_generated) {
                for (auto &val : m_VBOs) {
                        glDeleteBuffers(1, &val);
                }
                m_VBOs.clear();
                // glDeleteBuffers(1, &m_VBO);
                // }
                vbo_generated = false;
        }
}

void Model::loadData() {
        // m_vboCount = 0;
        genVAO();
        // for (int &i : dimensions) {
                addVBO(mesh->vertexPositions);
                // m_VBOs.push_back(i);
        // }
        // if (mesh->textureCoords.size()>0)
        //     addVBO(2, mesh->textureCoords);
        // if (mesh->indices.size()>0)
        //     addEBO(mesh->indices);
}

void Model::bindVAO() { glBindVertexArray(m_VAO); }

void Model::genVAO() {
        vao_generation = true;
        glGenVertexArrays(1, &m_VAO);
        glBindVertexArray(m_VAO);
}

void Model::addVBO(const std::vector<GLfloat> &data) {
        vbo_generated = true;
        GLuint m_VBO1;
        glGenBuffers(1, &m_VBO1);
        m_VBOs.push_back(m_VBO1);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO1);
        glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(GLfloat),
                     data.data(), GL_STATIC_DRAW);

        GLuint vbo_count;
        // vertex pos
        glVertexAttribPointer(vbo_count, 3, GL_FLOAT, GL_FALSE,
                              8 * sizeof(float), (void *)0);
        glEnableVertexAttribArray(vbo_count++);
        // m_buffers.push_back(m_vboCount);
        // texture pos
        glVertexAttribPointer(vbo_count, 2, GL_FLOAT, GL_FALSE,
                              8 * sizeof(float), (void *)(3 * sizeof(float)));
        glEnableVertexAttribArray(vbo_count++);
        // m_buffers.push_back(m_vboCount);
        // normal
        glVertexAttribPointer(vbo_count, 3, GL_FLOAT, GL_FALSE,
                              8 * sizeof(float), (void *)(5 * sizeof(float)));
        glEnableVertexAttribArray(vbo_count++);
        // m_buffers.push_back(m_vboCount);
}

