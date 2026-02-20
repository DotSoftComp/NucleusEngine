#ifndef __IGPU_H__
#define __IGPU_H__

#include <stdio.h>

enum class BufferType
{
    Vertex,
    Index
};

class IGPUBuffer
{
public:
    virtual ~IGPUBuffer() = default;
    virtual void Upload(const void* data, size_t size) = 0;
    virtual void Bind() = 0;
};

class IVertexArray
{
public:
    virtual ~IVertexArray() = default;
    virtual void Bind() = 0;
    virtual void Unbind() = 0;
    virtual void Enable() = 0;
};

#endif // __IGPU_H__