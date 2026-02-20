#pragma once
#include "Rendering/IRenderer.hpp"
#include "EngineExports.h"

#include <memory>

class NO_Mesh;

class NUCLEUS_ENGINE_API OpenGLRenderer : public IRenderer
{
public:
    OpenGLRenderer() = default;
    virtual ~OpenGLRenderer() override;

    void Init(const RenderTargetDesc &desc) override;
    void BeginFrame() override;
    void DrawTriangle() override;

    std::unique_ptr<IVertexArray> CreateVertexArray() override;
    std::unique_ptr<IGPUBuffer> CreateBuffer(const BufferType& type) override;

    void DrawMesh(NO_Mesh *mesh) override;

    void EndFrame() override;
};