#ifndef __OPENGLBUFFER_H__
#define __OPENGLBUFFER_H__

#include "Rendering/IGPU.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Rendering/IGPU.hpp"

class GLBuffer : public IGPUBuffer
{
public:
    GLBuffer(BufferType type)
    {
        m_target = (type == BufferType::Vertex)
            ? GL_ARRAY_BUFFER
            : GL_ELEMENT_ARRAY_BUFFER;

        glGenBuffers(1, &m_id);
    }

    ~GLBuffer()
    {
        glDeleteBuffers(1, &m_id);
    }

    void Bind() override
    {
        glBindBuffer(m_target, m_id);
    }

    void Upload(const void* data, size_t size) override
    {
        glBindBuffer(m_target, m_id);
        glBufferData(m_target, size, data, GL_STATIC_DRAW);
    }

private:
    GLuint m_id = 0;
    GLenum m_target = GL_ARRAY_BUFFER;
};
#endif // __OPENGLBUFFER_H__