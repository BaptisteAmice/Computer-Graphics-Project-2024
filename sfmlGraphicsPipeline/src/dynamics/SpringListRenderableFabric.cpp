#include "./../../include/dynamics/SpringListRenderableFabric.hpp"
#include "../../include/log.hpp"
#include "../../include/gl_helper.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

#include <cstdlib> // Pour rand()
#include <ctime>   // Pour srand()

SpringListRenderableFabric::~SpringListRenderableFabric()
{}

SpringListRenderableFabric::SpringListRenderableFabric(ShaderProgramPtr shaderProgram, std::list<SpringForceFieldPtr>& springForceFields) :
    MeshRenderable(shaderProgram, false),
    m_springForceFields(springForceFields)
{
    m_mode = GL_QUADS;
    //Create geometric data
    size_t springNumber =  m_springForceFields.size();
    m_positions.resize(4*springNumber);
    m_colors.resize(4*springNumber, glm::vec4(0.0,0.0,1.0,1.0));
    m_normals.resize(4*springNumber, glm::vec3(1.0,1.0,1.0));

    update_spring_positions();
    generate_random_colors();
    update_all_buffers();
}

void SpringListRenderableFabric::update_spring_positions() {
    size_t i = 0;

    // Ensure we have enough springs to form squares
    if (m_springForceFields.size() < 2) {
        return;
    }

    // Use an iterator to traverse the list
    auto it = m_springForceFields.begin();
    while (std::next(it) != m_springForceFields.end()) {
        // Get two consecutive springs
        const SpringForceFieldPtr& spring1 = *it;
        const SpringForceFieldPtr& spring2 = *std::next(it);

        // Get positions of the particles for the first spring
        glm::vec3 A = spring1->getParticle1()->getPosition();
        glm::vec3 B = spring1->getParticle2()->getPosition();

        // Get positions of the particles for the second spring
        glm::vec3 C = spring2->getParticle1()->getPosition();
        glm::vec3 D = spring2->getParticle2()->getPosition();

        // Store the quad vertices (A, B, D, C)
        m_positions[4 * i]     = A; // First corner
        m_positions[4 * i + 1] = B; // Second corner
        m_positions[4 * i + 2] = D; // Third corner
        m_positions[4 * i + 3] = C; // Fourth corner

        ++i; // Increment index for the next quad

        // Move to the next pair of springs
        ++it;
    }

    // Update the GPU buffers with the new positions
    update_all_buffers();
}



void SpringListRenderableFabric::do_draw()
{
    //Update vertices positions from particle's positions
    update_spring_positions();
    update_positions_buffer();

    glLineWidth(3.0);
    MeshRenderable::do_draw();
    glLineWidth(1.0);
}



void SpringListRenderableFabric::generate_random_colors() {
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

