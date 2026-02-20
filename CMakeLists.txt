cmake_minimum_required(VERSION 3.26)
project(NucleusEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================
# Include directories
# =========================
include_directories(
    Engine/Defines
    Engine/Source
)


# =========================
# Télécharger GLFW si absent
# =========================
include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)

FetchContent_MakeAvailable(glfw)

# =========================
# Engine DLL
# =========================
file(GLOB_RECURSE ENGINE_SOURCES
    Engine/Source/*.cpp
)

add_library(Engine SHARED ${ENGINE_SOURCES})
target_compile_definitions(Engine PRIVATE ENGINE_CORE_EXPORTS)
target_compile_definitions(Engine PRIVATE NUCLEUS_USE_GLFW)
target_compile_definitions(Engine PRIVATE NUCLEUS_USE_OPENGL)
target_include_directories(Engine PRIVATE
    ${CMAKE_SOURCE_DIR}/Engine/ThirdParty/glad/include
)

target_sources(Engine PRIVATE
    Engine/ThirdParty/glad/src/glad.c
)

target_link_libraries(Engine
    PRIVATE
        opengl32
)

# Lier GLFW à la DLL
target_link_libraries(Engine PRIVATE glfw)

if (WIN32)
    target_link_libraries(Engine PRIVATE opengl32)
elseif(UNIX)
    target_link_libraries(Engine PRIVATE GL X11 pthread)
endif()
# =========================
# Launcher executable
# =========================
add_executable(NucleusLauncher
    Runtime/Launcher/main.cpp
)
add_dependencies(NucleusLauncher Engine)
target_link_libraries(NucleusLauncher PRIVATE Engine)