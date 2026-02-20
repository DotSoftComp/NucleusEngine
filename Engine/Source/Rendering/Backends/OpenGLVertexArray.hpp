#ifndef __OPENGLVERTEXARRAY_H__
#define __OPENGLVERTEXARRAY_H__

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Rendering/IGPU.hpp"
#include "Asset/Vertex.hpp"

class GLVertexArray : public IVertexArray
{
public:
    GLVertexArray()
    {
        glGenVertexArrays(1, &m_id);
    }

    ~GLVertexArray()
    {
        glDeleteVertexArrays(1, &m_id);
    }

    void Bind() override
    {
        glBindVertexArray(m_id);
    }

    void Unbind() override
    {
        glBindVertexArray(0);
    }

    void Enable() override
    {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(
            0,                                 // location
            3,                                 // taille (vec3)
            GL_FLOAT,                          // type
            GL_FALSE,                          // normalisation
            sizeof(Vertex),                    // stride
            (void *)offsetof(Vertex, Position) // offset
        );
    }

    GLuint GetID() const { return m_id; }

private:
    GLuint m_id = 0;
};
#endif // __OPENGLVERTEXARRAY_H__