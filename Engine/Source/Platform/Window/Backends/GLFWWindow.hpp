#pragma once
#include "Platform/Window/IWindow.hpp"
#include <GLFW/glfw3.h>

class GLFWWindow : public IWindow
{
public:
    GLFWWindow(const WindowDesc& desc);
    ~GLFWWindow() override;

    void PollEvents() override;
    void SwapBuffers() override;

    bool ShouldClose() const override;

    uint32_t GetWidth() const override;
    uint32_t GetHeight() const override;

private:
    GLFWwindow* m_handle = nullptr;
    uint32_t m_width = 0;
    uint32_t m_height = 0;
};