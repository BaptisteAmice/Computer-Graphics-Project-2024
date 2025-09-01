#ifndef TEXTURED_PARTICLE_RENDERABLE_HPP
#define TEXTURED_PARTICLE_RENDERABLE_HPP

#include "ParticleRenderable.hpp"
#include "ShaderProgram.hpp"
#include "SFML/Graphics/Image.hpp"

class TexturedParticleRenderable : public ParticleRenderable
{
public:
    TexturedParticleRenderable(ShaderProgramPtr shaderProgram, const ParticlePtr& particle, const std::string& filename, unsigned int strips = 10, unsigned int slices = 10);
    virtual ~TexturedParticleRenderable();

protected:
    virtual void do_draw() override;

private:
    void loadTexture(const std::string& filename);
    void update_texture_buffer();

    sf::Image m_image;  // SFML image for texture
    GLuint m_textureID; // OpenGL texture ID
    std::vector<glm::vec2> m_texCoords;  // Texture coordinates for particles
};

typedef std::shared_ptr<TexturedParticleRenderable> TexturedParticleRenderablePtr;

#endif // TEXTURED_PARTICLE_RENDERABLE_HPP
