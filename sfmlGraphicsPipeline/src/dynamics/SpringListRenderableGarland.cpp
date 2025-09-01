#include "./../../include/dynamics/SpringListRenderableGarland.hpp"
#include "../../include/log.hpp"
#include "../../include/gl_helper.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

SpringListRenderableGarland::~SpringListRenderableGarland()
{}

SpringListRenderableGarland::SpringListRenderableGarland(ShaderProgramPtr shaderProgram, std::list<SpringForceFieldPtr>& springForceFields) :
    MeshRenderable(shaderProgram, false),
    m_springForceFields(springForceFields)
{
    m_mode = GL_TRIANGLES;
    //Create geometric data
    size_t springNumber =  m_springForceFields.size();
    m_positions.resize(3*springNumber);
    m_colors.resize(3*springNumber, glm::vec4(1.0,0.0,0.0,1.0));
    m_normals.resize(3*springNumber, glm::vec3(1.0,1.0,1.0));

    update_spring_positions();

    update_all_buffers();
}

void SpringListRenderableGarland::update_spring_positions(){
    size_t i = 0;
    int first = 0;
    int last = m_springForceFields.size() - 1;

    for (const SpringForceFieldPtr & spring : m_springForceFields){

        //ignore the first and last spring
        if (i != first && i != last) {   
            glm::vec3 pos1 = spring->getParticle1()->getPosition();
            glm::vec3 pos2 = spring->getParticle2()->getPosition();

            glm::vec3 pos3 = 
            ((pos1 + pos2) / 2.0f + glm::normalize(glm::cross(pos2 - pos1, glm::vec3(0.0f, 0.0f, 20.0f))) * glm::length(pos2 - pos1));


            m_positions[3*i+0] = pos1;
            m_positions[3*i+1] = pos2;
            m_positions[3*i+2] = pos3;
        }
        ++i;
    }
}

void SpringListRenderableGarland::do_draw()
{
    //Update vertices positions from particle's positions
    update_spring_positions();
    update_positions_buffer();

    glLineWidth(3.0);
    MeshRenderable::do_draw();
    glLineWidth(1.0);
}

void SpringListRenderableGarland::generate_random_colors() {
    // Initialise le générateur de nombres aléatoires
    std::srand(static_cast<unsigned>(std::time(0)));

    size_t springNumber = m_springForceFields.size();
    for (size_t i = 0; i < springNumber; ++i) {
        // Générer une couleur aléatoire (r, g, b) avec alpha = 1.0
        glm::vec4 randomColor(
            static_cast<float>(std::rand()) / RAND_MAX, // r
            static_cast<float>(std::rand()) / RAND_MAX, // g
            static_cast<float>(std::rand()) / RAND_MAX, // b
            1.0f                                       // a
        );

        // Appliquer la même couleur pour les sommets du carré
        m_colors[3 * i + 0] = randomColor; // Premier sommet du triangle 1
        m_colors[3 * i + 1] = randomColor; // Second sommet du triangle 2
        m_colors[3 * i + 2] = randomColor; 

    }
    update_colors_buffer(); // Mettez à jour le buffer GPU
}

void SpringListRenderableGarland::set_color(std::string color) {
    glm::vec4 color_vec;
    if (color == "random") {
        generate_random_colors();
        return;
    } else {
        if (color == "red") {
            color_vec = glm::vec4(1.0, 0.0, 0.0, 1.0);
        } else if (color == "green") {
            color_vec = glm::vec4(0.0, 1.0, 0.0, 1.0);
        } else if (color == "blue") {
            color_vec = glm::vec4(0.0, 0.0, 1.0, 1.0);
        } else {
            color_vec = glm::vec4(1.0, 1.0, 1.0, 1.0);
        }

        for (size_t i = 0; i < m_colors.size(); ++i) {
            m_colors[i] = color_vec;
        }
    }
    update_colors_buffer();
}