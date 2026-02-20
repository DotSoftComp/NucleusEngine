#ifndef __VERTEX_H__
#define __VERTEX_H__

#include "Math/NucleusMath.hpp"

struct Vertex {
    Nucleus::Math::Vec3f Position;
    Nucleus::Math::Vec3f Normal;
    Nucleus::Math::Vec3f Tangent;
    Nucleus::Math::Vec2f UV;
};

#endif // __VERTEX_H__