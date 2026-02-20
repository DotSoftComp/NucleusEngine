// Engine/Defines/EngineExports.h
#pragma once

#ifdef _WIN32
    #ifdef ENGINE_CORE_EXPORTS
        #define NUCLEUS_ENGINE_API __declspec(dllexport)
    #else
        #define NUCLEUS_ENGINE_API __declspec(dllimport)
    #endif
#else
    #define NUCLEUS_ENGINE_API
#endif