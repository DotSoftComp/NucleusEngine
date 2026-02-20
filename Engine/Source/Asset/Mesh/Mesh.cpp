#include "Mesh.hpp"

#include "Rendering/IRenderer.hpp"

NO_Mesh::NO_Mesh() : NucleusObject("Mesh")
{
    // --- Vertices d'un cube centré à l'origine, taille 1 ---
    m_vertices = {
        // Front face
        {{-0.5f, -0.5f,  0.5f}}, // 0
        {{ 0.5f, -0.5f,  0.5f}}, // 1
        {{ 0.5f,  0.5f,  0.5f}}, // 2
        {{-0.5f,  0.5f,  0.5f}}, // 3

        // Back face
        {{-0.5f, -0.5f, -0.5f}}, // 4
        {{ 0.5f, -0.5f, -0.5f}}, // 5
        {{ 0.5f,  0.5f, -0.5f}}, // 6
        {{-0.5f,  0.5f, -0.5f}}, // 7
    };

    // --- Indices pour triangles (2 par face) ---
    m_indices = {
        // Front
        0, 1, 2,
        2, 3, 0,
        // Right
        1, 5, 6,
        6, 2, 1,
        // Back
        5, 4, 7,
        7, 6, 5,
        // Left
        4, 0, 3,
        3, 7, 4,
        // Top
        3, 2, 6,
        6, 7, 3,
        // Bottom
        4, 5, 1,
        1, 0, 4
    };
}

void NO_Mesh::UploadToGPU(IRenderer *renderer)
{
    VAO = renderer->CreateVertexArray();
    VAO->Bind();
    VBO = renderer->CreateBuffer(BufferType::Vertex);
    EBO = renderer->CreateBuffer(BufferType::Index);

    VBO->Upload(m_vertices.data(), m_vertices.size() * sizeof(Vertex));
    EBO->Upload(m_indices.data(), m_indices.size() * sizeof(uint32_t));

    VAO->Enable();

    VAO->Unbind();
}
