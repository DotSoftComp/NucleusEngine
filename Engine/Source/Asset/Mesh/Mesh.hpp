#ifndef __MESH_H__
#define __MESH_H__

#include "EngineExports.h"
#include "Core/NucleusObject/NucleusObject.h"
#include "Math/NucleusMath.hpp"

#include "Asset/Vertex.hpp"
#include "Rendering/IRenderer.hpp"

#include <vector>
#include <memory>

class IVertexArray;
class IGPUBuffer;

class NUCLEUS_ENGINE_API NO_Mesh : public NucleusObject
{
public:
    NO_Mesh();

    Nucleus::Math::Transformf m_transform;
    std::vector<Vertex> m_vertices;   
    std::vector<uint32_t> m_indices; 

    std::unique_ptr<IVertexArray> VAO;
    std::unique_ptr<IGPUBuffer> VBO;
    std::unique_ptr<IGPUBuffer> EBO;

    void UploadToGPU(IRenderer* renderer);

    // std::shared_ptr<Material> Material; 
};

#endif // __MESH_H__