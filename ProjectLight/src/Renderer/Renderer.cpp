#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Renderer.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"

glm::mat4 Renderer::ProjectionMatrix = glm::mat4(1.0f);
glm::mat4 Renderer::ViewMatrix = glm::mat4(1.0f);
glm::mat4 Renderer::ModelMatrix = glm::mat4(1.0f);

void Renderer::CreateRenderer(glm::mat4 ProjectionMatrix) {
    Renderer::ProjectionMatrix = ProjectionMatrix;
    Renderer::ViewMatrix = glm::lookAt(
        glm::vec3(4,3,3), // Camera is at (4,3,3), in World Space
        glm::vec3(0,0,0), // and looks at the origin
        glm::vec3(0,1,0)  // Head is up (set to 0,-1,0 to look upside-down)
    );
}

void Renderer::DestroyRenderer() {

}

void Renderer::SetClearColour(const glm::vec4& color) {
    glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::Clear() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

glm::mat4 Renderer::GetModelViewMatrix() {
    glm::mat4 mvp = glm::mat4(1.0f);
    mvp = Renderer::ProjectionMatrix * Renderer::ViewMatrix * Renderer::ModelMatrix; // Remember, matrix multiplication is the other way around
    return mvp;
}

void Renderer::Render(Shader* shader, unsigned int vertexArray) {
    shader->Bind();
    glm::mat4 mvp = GetModelViewMatrix();
    shader->UploadUniformMat4("MVP", mvp);
    
	glBindVertexArray(vertexArray);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

void Renderer::RenderBuffer(Shader* shader, VertexArray* va) {
    shader->Bind();
    glm::mat4 mvp = GetModelViewMatrix();
    shader->UploadUniformMat4("MVP", mvp);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, va->getArray());
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,                  // stride
        (void*)0            // array buffer offset
    );
    // Draw the triangle !
    glDrawArrays(GL_TRIANGLES, 0, 36); // Starting from vertex 0; 3 vertices total -> 1 triangle
    glDisableVertexAttribArray(0);
}