#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <iostream>

#include "Renderer.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../Logs/Logs.h"
#include "../../World/WorldObject.h"

glm::mat4 Renderer::ProjectionMatrix = glm::mat4(1.0f);
glm::mat4 Renderer::ViewMatrix = glm::mat4(1.0f);
glm::mat4 Renderer::ModelMatrix = glm::mat4(1.0f);
glm::vec3 Renderer::CameraPosition = glm::vec3(0.0f);
float Renderer::CameraRotation = 0.0f;

void Renderer::CreateRenderer(glm::mat4 ProjectionMatrix) {
    Renderer::ProjectionMatrix = ProjectionMatrix;
    // Renderer::CameraPosition = glm::vec3(0,0,15);
    Renderer::CameraPosition = glm::vec3(3,3,3);
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), Renderer::CameraPosition) * glm::rotate(glm::mat4(1.0f), Renderer::CameraRotation, glm::vec3(0, 1, 0));
    Renderer::ViewMatrix = glm::inverse(transform);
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

void Renderer::UpdateCamera(int x, int y, int z, float rotation, glm::vec3 rotationAxis) {
    Renderer::CameraPosition = glm::vec3(Renderer::CameraPosition.x + x, Renderer::CameraPosition.y + y, Renderer::CameraPosition.z + z);
    Renderer::CameraRotation += rotation;
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), Renderer::CameraPosition) * glm::rotate(glm::mat4(1.0f), Renderer::CameraRotation, rotationAxis);
    Renderer::ViewMatrix = glm::inverse(transform);
    Logs::CreateLog(std::string("Camera at position: ") + 
        std::to_string(Renderer::CameraPosition.x) + ", " + 
        std::to_string(Renderer::CameraPosition.y) + ", " + 
        std::to_string(Renderer::CameraPosition.z),
        Data
    );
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
    glBindBuffer(GL_ARRAY_BUFFER, va->GetArray());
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

void Renderer::RenderWorldObject(WorldObject* worldObject) {
    VertexArray va = worldObject->GetVertexArray();
    if (va.Is3D())  Render3DWorldObject(worldObject);
    else            Render2DWorldObject(worldObject);
}


void Renderer::Render3DWorldObject(WorldObject* worldObject) {
    Shader shader = worldObject->GetShader();
    VertexArray va = worldObject->GetVertexArray();
    shader.Bind();
    glm::mat4 mvp = GetModelViewMatrix();
    shader.UploadUniformMat4("MVP", mvp);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, va.GetArray());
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

void Renderer::Render2DWorldObject(WorldObject* worldObject) {
    Shader shader = worldObject->GetShader();
    VertexArray va = worldObject->GetVertexArray();
    shader.Bind();
    glm::mat4 mvp = GetModelViewMatrix();
    shader.UploadUniformMat4("MVP", mvp);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, va.GetArray());
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,                  // stride
        (void*)0            // array buffer offset
    );
    
    glDrawArrays(GL_LINES, 0, 2);
    glDisableVertexAttribArray(0);
}