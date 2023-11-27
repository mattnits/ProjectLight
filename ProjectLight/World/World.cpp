#include <glad/glad.h>

#include "World.h"
#include "WorldObject.h"
#include "../src/Objects/Hexagon/Hexagon.h"
#include "../src/Objects/Tile/Tile.h"
#include "../src/Objects/Cube.h"
#include "../src/Objects/Line/Line.h"
#include "../src/Objects/Triangle/Triangle.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include "../src/Renderer/Renderer.h"
#include <memory>

World::World() {}

void World::Destroy() {
    for ( std::vector<WorldObject*>::iterator i = m_WorldObjects.begin(); i != m_WorldObjects.end(); ++i ) {
        delete *i;
    }
    
    m_WorldObjects.clear(); 
}

void World::CreateItems() {
    m_WorldObjects.push_back(new Line( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 2.0f, 0.0f, 0.0f ), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f ) ) );
    m_WorldObjects.push_back(new Line( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 0.0f, 2.0f, 0.0f ), glm::vec4(0.0f, 1.0f, 0.0f, 1.0f ) ) );
    // m_WorldObjects->push_back(new Line( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 0.0f, 0.0f, 2.0f ), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f ) ) );
    // m_WorldObjects->push_back(new Triangle());
    // m_WorldObjects->push_back(new Cube());
    // m_WorldObjects->push_back(new Hexagon());
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 0.0f, 0.196f, 1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.0f, 0.0f, 0.196f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)) );

}

void World::Render() {
    if (Renderer::GetWireframeValue()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    for (auto obj = m_WorldObjects.cbegin(); obj != m_WorldObjects.cend(); ++obj) {
        (*obj)->Render();
    }

    // unsigned int vao1;
    // unsigned int vb1;
    // unsigned int vao2;
    // unsigned int vb2;
    
    // glm::mat4 mvp = Renderer::GetModelViewMatrix();
    // float positions1[] = {
    //     0.0f, 0.0f, 0.0f,
    //     2.0f, 0.0f, 0.0f,
    // };
    // // VertexArray* v1 = new VertexArray(positions1, 6, false);

    // glGenVertexArrays(1, &vao1);
    // glGenBuffers(1, &vb1);
    // glBindVertexArray(vao1);

    // glGenBuffers(1, &vb1);
    // glBindBuffer(GL_ARRAY_BUFFER, vb1); 

    // glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6, positions1, GL_STATIC_DRAW);
    
    // glVertexAttribPointer(
    //     0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
    //     3,                  // size
    //     GL_FLOAT,           // type
    //     GL_FALSE,           // normalized?
    //     3 * sizeof(float),                  // stride
    //     (void*)0            // array buffer offset
    // );
    // glEnableVertexAttribArray(0);

    // Shader* s1 = new Shader("Line/Line.vert", "Line/Line.frag");
    // glm::vec4 c1 = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
    // s1->Bind();
    // s1->UploadUniformMat4("MVP", mvp);
    // s1->UploadUniformVec3("color", c1);
    // glBindBuffer(GL_ARRAY_BUFFER, vao1);
    // glDrawArrays(GL_LINES, 0, 2);

    // float positions2[] = {
    //     0.0f, 0.0f, 0.0f,
    //     0.0f, 2.0f, 0.0f,
    // };
    // // std::unique_ptr<VertexArray> v2(new VertexArray(positions1, 6, false));
    // glGenVertexArrays(1, &vao2);
    // glGenBuffers(1, &vb2);
    // glBindVertexArray(vao2);

    // glGenBuffers(1, &vb2);
    // glBindBuffer(GL_ARRAY_BUFFER, vb2); 

    // glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6, positions2, GL_STATIC_DRAW);
    
    // glVertexAttribPointer(
    //     0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
    //     3,                  // size
    //     GL_FLOAT,           // type
    //     GL_FALSE,           // normalized?
    //     3 * sizeof(float),  // stride
    //     (void*)0            // array buffer offset
    // );
    // glEnableVertexAttribArray(0);

    // Shader* s2 = new Shader("Line/Line.vert", "Line/Line.frag");
    // glm::vec4 c2 = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f );
    // s2->Bind();
    // s2->UploadUniformMat4("MVP", mvp);
    // s2->UploadUniformVec3("color", c2);
    // // vao2 = v2->GetArrayBuffer();
    // glBindBuffer(GL_ARRAY_BUFFER, vao2);
    // glDrawArrays(GL_LINES, 0, 2);
}