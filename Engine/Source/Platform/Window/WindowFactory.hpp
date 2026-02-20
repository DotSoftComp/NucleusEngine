#pragma once
#include <memory>
#include "Platform/Window/IWindow.hpp"
#include "EngineExports.h"

enum class NUCLEUS_ENGINE_API EWindowBackend
{
    GLFW,
    Win32
};

class NUCLEUS_ENGINE_API S_Window
{
public:
    static std::unique_ptr<IWindow> Create(const WindowDesc& desc);
};