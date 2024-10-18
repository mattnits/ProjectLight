#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <iostream>

#include "src/Logs/Logs.h"

#include "Renderer.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../../World/WorldObject.h"

bool DefaultRenderer::WireframeActive = false;


void DefaultRenderer::SetClearColour(const glm::vec4& color) {
    glClearColor(color.r, color.g, color.b, color.a);
}

void DefaultRenderer::Clear() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}