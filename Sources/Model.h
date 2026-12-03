#ifndef MODEL_H
#define MODEL_H

#include "Mesh.h"
#include <vector>


/// A mesh on the GPU (OpenGL)
class Model {
    public:

        /// Some constructor
        Model() = default;
        /// Default constructor
        Model(Mesh* mesh);
        /// Destructor
        ~Model();

        void deallocateGpuMemory();

        Mesh * mesh;
        /// Loads the mesh on the gpu using \a dimensions
        void loadData();

        /// Adds Vertex-Array Object on the gpu
        void genVAO();
        /// Adds Vertex Buffer object on gpu
        void addVBO(const std::vector<GLfloat>& data);
        /// Binds the Vertex Array Object (for rendering purposes for example)
        void bindVAO();

    private:
        // unsigned int m_vboCount;
        unsigned int m_VAO;
        unsigned int m_EBO;
        unsigned int m_indicesCount;

        bool vbo_generated = false;
        bool vao_generation = false;
        bool ebo_generated = false;


        // std::vector<GLuint> m_buffers;
        std::vector<GLuint> m_VBOs;


};

#endif
