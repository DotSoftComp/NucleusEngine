#include "EngineCore.hpp"
#include "Log.hpp"
#include "Platform/Window/IWindow.hpp"
#include "Platform/Window/WindowFactory.hpp"
#include "Rendering/RendererFactory.hpp"

#include "Asset/Mesh/Mesh.hpp"


NO_NucleusEngine::NO_NucleusEngine() : NucleusObject("NucleusEngine")
{
}

NO_NucleusEngine& NO_NucleusEngine::Get()
{
    static NO_NucleusEngine instance;
    return instance;
}

void NO_NucleusEngine::Initialization()
{    
    WindowDesc desc;
    desc.Title = "Nucleus Engine";

    m_window = S_Window::Create(desc);

    m_renderer = S_Renderer::Create(ERendererBackend::OpenGL);
    m_renderer->Init({desc.Width,desc.Height});
    
    mesh = new NO_Mesh;
    mesh->UploadToGPU(m_renderer.get());
}

void NO_NucleusEngine::Update()
{
    static int frame = 0;
    mesh->m_transform.rotation = mesh->m_transform.rotation.EulerXYZ(frame / 360.0f, frame / 150.0f, 0);
    frame++;
}

void NO_NucleusEngine::Render()
{

    m_renderer->BeginFrame();

    m_renderer->DrawMesh(mesh);
    
    m_renderer->EndFrame();
    m_window->PollEvents();
    m_window->SwapBuffers();
}

void NO_NucleusEngine::Shutdown()
{
}

int NO_NucleusEngine::Run()
{
    Initialization();

    while (!m_window->ShouldClose())
    {
        Update();
        Render();
    }

    Shutdown();
    return 0;
}
