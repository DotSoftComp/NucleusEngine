#include "Platform/Window/WindowFactory.hpp"
#ifdef NUCLEUS_USE_GLFW
#include "Platform/Window/Backends/GLFWWindow.hpp"
#endif

std::unique_ptr<IWindow> S_Window::Create(const WindowDesc& desc)
{
#ifdef NUCLEUS_USE_GLFW
    return std::make_unique<GLFWWindow>(desc);
#else
    return nullptr;// static_assert(false, "No window backend selected");
#endif
}