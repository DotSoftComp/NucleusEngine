#pragma once
#include "IRenderer.hpp"
#include <memory>
#include "EngineExports.h"

#ifdef NUCLEUS_USE_OPENGL
#include "Rendering/Backends/OpenGLRenderer.hpp"
#endif

enum class NUCLEUS_ENGINE_API ERendererBackend
{
    OpenGL,
    // DX12, Vulkan...
};

class NUCLEUS_ENGINE_API S_Renderer
{
public:
    static std::unique_ptr<IRenderer> Create(ERendererBackend backend)
    {
        switch (backend)
        {
#ifdef NUCLEUS_USE_OPENGL
        case ERendererBackend::OpenGL:
            return std::make_unique<OpenGLRenderer>();
#endif

            // case ERendererBackend::DX12: return std::make_unique<DX12Renderer>();
        }
        return nullptr;
    }
};