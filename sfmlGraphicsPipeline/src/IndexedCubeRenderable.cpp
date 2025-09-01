#include "./../include/IndexedCubeRenderable.hpp"
#include "./../include/gl_helper.hpp"
#include "./../include/log.hpp"
#include "./../include/Utils.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

IndexedCubeRenderable::IndexedCubeRenderable(ShaderProgramPtr shaderProgram)
  : Renderable(shaderProgram), m_vBuffer(0), m_iBuffer(0)
{
    // Define the 8 unique vertices of the cube
    m_positions = {
        glm::vec3(-1, -1,  1), // 0: front-bottom-left
        glm::vec3( 1, -1,  1), // 1: front-bottom-right
        glm::vec3( 1,  1,  1), // 2: front-top-right
        glm::vec3(-1,  1,  1), // 3: front-top-left
        glm::vec3(-1, -1, -1), // 4: back-bottom-left
        glm::vec3( 1, -1, -1), // 5: back-bottom-right
        glm::vec3( 1,  1, -1), // 6: back-top-right
        glm::vec3(-1,  1, -1)  // 7: back-top-left
    };

    // Define the indices for each face of the cube (two triangles per face)
    m_indices = {
        // Front face
        0, 1, 2, 0, 2, 3,
        // Back face
        5, 4, 7, 5, 7, 6,
        // Left face
        4, 0, 3, 4, 3, 7,
        // Right face
        1, 5, 6, 1, 6, 2,
        // Top face
        3, 2, 6, 3, 6, 7,
        // Bottom face
        4, 5, 1, 4, 1, 0
    };

    // Assign a single color for each vertex
    m_colors = {
        glm::vec3(1, 0, 0), // red
        glm::vec3(0, 1, 0), // green
        glm::vec3(0, 0, 1), // blue
        glm::vec3(1, 1, 0), // yellow
        glm::vec3(0, 1, 1), // cyan
        glm::vec3(1, 0, 1), // magenta
        glm::vec3(1, 1, 1), // white
        glm::vec3(0, 0, 0)  // black
    };

    //Create buffers
    glGenBuffers(1, &m_vBuffer); //vertices
    glBindBuffer(GL_ARRAY_BUFFER, m_vBuffer);
    glBufferData(GL_ARRAY_BUFFER, m_positions.size() * sizeof(glm::vec3), m_positions.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &m_cBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer);
    glBufferData(GL_ARRAY_BUFFER, m_colors.size()*sizeof(glm::vec3), m_colors.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &m_iBuffer); // Index buffer
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(unsigned int), m_indices.data(), GL_STATIC_DRAW);
}

void IndexedCubeRenderable::do_draw()
{
    // Get the identifier ( location ) of the uniform modelMat in the shader program
    int modelLocation = m_shaderProgram->getUniformLocation("modelMat");
    glUniformMatrix4fv( modelLocation , 1, GL_FALSE , glm::value_ptr( m_model ));

    // Bind and enable vertex position attribute
    int positionLocation = m_shaderProgram->getAttributeLocation("vPosition");
    glEnableVertexAttribArray( positionLocation );
    glBindBuffer( GL_ARRAY_BUFFER , m_vBuffer );
    glVertexAttribPointer( positionLocation, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    // Bind and enable vertex color attribute
    int colorLocation = m_shaderProgram->getAttributeLocation("vColor");
    glEnableVertexAttribArray(colorLocation);
    glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer);
    glVertexAttribPointer(colorLocation, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    // Bind the index buffer and draw elements
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iBuffer);
    glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, (void*)0);

    // Release the vertex attribute array
    glDisableVertexAttribArray( positionLocation );
    glDisableVertexAttribArray(colorLocation);
}

IndexedCubeRenderable::~IndexedCubeRenderable()
{
    glcheck(glDeleteBuffers(1, &m_vBuffer));
    glcheck(glDeleteBuffers(1, &m_cBuffer));
    glcheck(glDeleteBuffers(1, &m_iBuffer));
}
