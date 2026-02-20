#pragma once

#include <string>
#include <cstdint>
#include "EngineExports.h"

struct NUCLEUS_ENGINE_API WindowDesc
{
    uint32_t Width = 1280;
    uint32_t Height = 720;
    std::string Title = "Nucleus Engine";
};

class NUCLEUS_ENGINE_API IWindow
{
public:
    virtual ~IWindow() = default;

    virtual void PollEvents() = 0;
    virtual void SwapBuffers() = 0;

    virtual bool ShouldClose() const = 0;

    virtual uint32_t GetWidth() const = 0;
    virtual uint32_t GetHeight() const = 0;
};