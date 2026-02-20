#pragma once
#include <memory>
#include "EngineExports.h"
#include "Rendering/IGPU.hpp"

class NO_Mesh;
class IVertexArray;


struct NUCLEUS_ENGINE_API RenderTargetDesc
{
    uint32_t Width = 1280;
    uint32_t Height = 720;
};

class NUCLEUS_ENGINE_API IRenderer
{
public:
    virtual ~IRenderer() = default;

    virtual void Init(const RenderTargetDesc& desc) = 0;
    virtual void BeginFrame() = 0;
    virtual void DrawTriangle() = 0; // juste pour le test  

    virtual std::unique_ptr<IVertexArray> CreateVertexArray() = 0;
    virtual std::unique_ptr<IGPUBuffer> CreateBuffer(const BufferType& type) = 0;

    virtual void DrawMesh(NO_Mesh* mesh) = 0;

    virtual void EndFrame() = 0;
};