/**
 * @file EngineCore.hpp
 * @author Dorian LEXTERIAQUE (dlexteriaque@gmail.com)
 * @brief Core of the engine managing game loops and component.
 * @version 0.1
 * @date 2026-02-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __ENGINECORE_H__
#define __ENGINECORE_H__

#include "Core/NucleusObject/NucleusObject.h"
#include "EngineExports.h"

#include <memory>

class IWindow;
class IRenderer;
class NO_Mesh;

class NUCLEUS_ENGINE_API NO_NucleusEngine : public NucleusObject
{
public:
    NO_NucleusEngine();

    static NO_NucleusEngine& Get();

    void Initialization();
    void Update();
    void Render();
    void Shutdown();

    int Run();
private:
    bool m_shouldQuit = false;
    std::unique_ptr<IWindow> m_window;
    std::unique_ptr<IRenderer> m_renderer;
    NO_Mesh* mesh = nullptr;
};



#endif // __ENGINECORE_H__