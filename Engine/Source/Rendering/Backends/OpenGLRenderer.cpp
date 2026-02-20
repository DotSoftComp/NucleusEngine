#include "OpenGLRenderer.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Math/NucleusMath.hpp"
#include "Rendering/IGPU.hpp"
#include "Rendering/Backends/OpenGLVertexArray.hpp"
#include "Rendering/Backends/OpenGLBuffer.hpp"
#include "Asset/Mesh/Mesh.hpp"

#include <iostream>
#include <memory>

static GLuint CompileShader(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char info[512];
        glGetShaderInfoLog(shader, 512, nullptr, info);
        std::cerr << "Shader compile error: " << info << std::endl;
    }
    return shader;
}

static GLuint CreateSimpleShader()
{
    const char *vertexSrc = R"(
#version 330 core
layout(location = 0) in vec3 aPos;

uniform mat4 uModel = mat4(1.0);
uniform mat4 uView = mat4(1.0);
uniform mat4 uProj = mat4(1.0);

out float vDepth;
out vec3 vPos;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    gl_Position = uProj * uView * worldPos;

    vPos = aPos;
    vDepth = gl_Position.z / gl_Position.w; // profondeur NDC (-1..1)
}
    )";

    const char *fragmentSrc = R"(
#version 330 core
out vec4 FragColor;

in float vDepth;
in vec3 vPos;

void main()
{
    // Effet de profondeur : plus loin = plus sombre
    float brightness = 1.0 - clamp(vDepth * 0.5 + 0.5, 0.0, 1.0);

    // “Edges” approximatifs : si proche des bords du cube
    float edge = step(0.48, abs(vPos.x)) + step(0.48, abs(vPos.y)) + step(0.48, abs(vPos.z));
    edge = clamp(edge, 0.0, 1.0);

    vec3 color = mix(vec3(0.8, 0.3, 0.2), vec3(0.0), brightness); // bord noir

    FragColor = vec4(color, 1.0);
}
    )";

    GLuint vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char info[512];
        glGetProgramInfoLog(program, 512, nullptr, info);
        std::cerr << "Shader link error: " << info << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

OpenGLRenderer::~OpenGLRenderer()
{
    // cleanup si nécessaire
}

void OpenGLRenderer::Init(const RenderTargetDesc &desc)
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD!" << std::endl;
        return;
    }
    glViewport(0, 0, desc.Width, desc.Height);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void OpenGLRenderer::BeginFrame()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void OpenGLRenderer::DrawTriangle()
{
}

void OpenGLRenderer::DrawMesh(NO_Mesh *mesh)
{
    if (!mesh)
        return;

    static GLuint shader = CreateSimpleShader();

    // bind vertex array du mesh
    mesh->VAO->Bind(); // retourne GLVertexArray derrière l'interface IVertexArray
    glUseProgram(shader);

    // si tu as une transform
    GLint modelLoc = glGetUniformLocation(shader, "uModel");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &mesh->m_transform.ToMat4()[0][0]);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);   
    glFrontFace(GL_CCW);
    // draw call
    glDrawElements(GL_TRIANGLES,
                   static_cast<GLsizei>(mesh->m_indices.size()),
                   GL_UNSIGNED_INT,
                   0);

    mesh->VAO->Unbind();
}

void OpenGLRenderer::EndFrame()
{
    // rien ici, swap buffer dans Window
}

std::unique_ptr<IVertexArray> OpenGLRenderer::CreateVertexArray()
{
    return std::make_unique<GLVertexArray>();
}

std::unique_ptr<IGPUBuffer> OpenGLRenderer::CreateBuffer(const BufferType &type)
{
    return std::make_unique<GLBuffer>(type);
}