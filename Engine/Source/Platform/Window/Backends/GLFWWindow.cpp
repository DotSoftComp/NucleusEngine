#include "GLFWWindow.hpp"

GLFWWindow::GLFWWindow(const WindowDesc& desc)
{
    glfwInit();
    m_handle = glfwCreateWindow(desc.Width, desc.Height, desc.Title.c_str(), nullptr, nullptr);
    glfwMakeContextCurrent(m_handle);
    m_width = desc.Width;
    m_height = desc.Height;
}

GLFWWindow::~GLFWWindow()
{
}

void GLFWWindow::PollEvents()
{
    glfwPollEvents();
}

void GLFWWindow::SwapBuffers()
{
    glfwSwapBuffers(m_handle);
}

bool GLFWWindow::ShouldClose() const
{
    return glfwWindowShouldClose(m_handle);
}

uint32_t GLFWWindow::GetWidth() const
{
    return 0;
}

uint32_t GLFWWindow::GetHeight() const
{
    return 0;
}
