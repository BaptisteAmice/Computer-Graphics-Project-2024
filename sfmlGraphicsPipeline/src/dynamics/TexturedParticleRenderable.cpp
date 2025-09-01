#include "./../../include/dynamics/TexturedParticleRenderable.hpp"
#include "./../../include/gl_helper.hpp"
#include "./../../include/log.hpp"
#include "./../../include/Utils.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include <SFML/Graphics/Image.hpp>
#include <iostream>

TexturedParticleRenderable::TexturedParticleRenderable(ShaderProgramPtr shaderProgram, const ParticlePtr& particle, const std::string& filename, unsigned int strips, unsigned int slices)
    : ParticleRenderable(shaderProgram, particle, strips, slices)
{
    // Load and bind the texture
    loadTexture(filename);
    
    // Generate texture coordinates (UV mapping for particles)
    m_texCoords.resize(m_positions.size(), glm::vec2(0.0f, 0.0f));
    
    // Update texture buffer (send texCoords to the GPU)
    update_texture_buffer();
}

TexturedParticleRenderable::~TexturedParticleRenderable()
{
    // Cleanup texture
    glDeleteTextures(1, &m_textureID);
}

void TexturedParticleRenderable::loadTexture(const std::string& filename)
{
    // Load image
    if (!m_image.loadFromFile(filename)) {
        std::cerr << "Error loading texture from file: " << filename << std::endl;
        return;
    }
    m_image.flipVertically(); // SFML flips the image vertically

    // Generate OpenGL texture
    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Load the texture into OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_image.getSize().x, m_image.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_image.getPixelsPtr());
    glBindTexture(GL_TEXTURE_2D, 0);
}

void TexturedParticleRenderable::update_texture_buffer()
{
    // Create a buffer for texture coordinates
    GLuint texCoordBuffer;
    glGenBuffers(1, &texCoordBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffer);
    glBufferData(GL_ARRAY_BUFFER, m_texCoords.size() * sizeof(glm::vec2), &m_texCoords[0], GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Attach the texture coordinates buffer to the vertex shader attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0); // Assuming texCoord attribute index is 1
    glEnableVertexAttribArray(1);
}

void TexturedParticleRenderable::do_draw()
{
    // Set the texture uniform
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
    glUniform1i(m_shaderProgram->getUniformLocation("uTexture"), 0);
    
    // Call the base class do_draw
    ParticleRenderable::do_draw();
    
    // Unbind texture after rendering
    glBindTexture(GL_TEXTURE_2D, 0);
}
