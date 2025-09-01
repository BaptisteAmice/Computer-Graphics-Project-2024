#include "./../../include/dynamics/ParticlePlaneCollision.hpp"

ParticlePlaneCollision::~ParticlePlaneCollision()
{}


ParticlePlaneCollision::ParticlePlaneCollision(ParticlePtr particle, PlanePtr plane, float restitution) :
    Collision(restitution)
{
    m_particle = particle;
    m_plane = plane;
}

void ParticlePlaneCollision::do_solveCollision()
{
    //Don't process fixed particles (Let's assume that the ground plane is fixed)
    if (m_particle->isFixed()) return;

    //Solve ParticlePlane collisions, update particle position and velocity after collision
    //Functions to use:
    //glm::dot(v1, v2): Return the dot product of two vector.
    //Plane::distanceToOrigin(): Return the distance to origin from the plane
    //Plane::normal(): Return the normal of the plane
    //Particle::getRadius(), Particle::getPosition(), Particle::getVelocity(), Particle::setPosition(), Particle::setVelocity()

    //Compute particle-plane distance
    glm::vec3 c = m_particle->getPosition();
    float r = m_particle->getRadius();

    glm::vec3 n = m_plane->normal();
    float distance = glm::abs(glm::dot(c, n) - m_plane->distanceToOrigin());
    
    //Project the particle on the plane
    //x1 = x1 − (d2plane − r1) n
    m_particle->setPosition(m_particle->getPosition() - (distance - m_particle->getRadius()) * m_plane->normal());

    //Compute post-collision velocity
    //v1 = ⃗u1 − (1 + e) ( ⃗u1.⃗n) ⃗n
    glm::vec3 u1 = m_particle->getVelocity();
    float e = m_restitution;
    m_particle->setVelocity(u1 - (1 + e) * glm::dot(u1, n) * n); 
}



bool testParticlePlane(const ParticlePtr &particle, const PlanePtr &plane)
{
    /* Equation of a plane passing through A and normal to n:
   * dot( p - A, n ) = dot( p, n ) - dot( A, n ) = 0
   * dot( A, n ) is stored in the "distanceToOrigin" of the plane.
   *
   * Equation of a particle of radius r centered in c:
   * dot( p - c, p - c ) = r²
   *
   * distance( plane, particle )
   *   = min( distance( plane, c ) - r, 0 )              //definition
   *   = min( abs( dot( c - A, n ) ) - r, 0 )
   *   = min( abs( dot( c, n ) - dot( A, n ) ) - r, 0 )
   *
   * So, there is intersection if distance( plane, particle ) = 0
   * <=> abs( dot( c, n ) - dot( A, n ) ) - r <= 0
   * <=> abs( dot( c, n ) - dot( A, n ) ) <= r
   */

    //Test collision between particle and plane
    //Functions to use:
    //glm::dot(v1, v2): Return the dot product of two vector.
    //Plane::distanceToOrigin(): Return the distance to origin from the plane
    //Plane::normal(): Return the normal of the plane
    //Particle::getRadius(), Particle::getPosition()

    glm::vec3 c = particle->getPosition();
    float r = particle->getRadius();

    glm::vec3 n = plane->normal();

    return glm::abs(glm::dot(c, n) - plane->distanceToOrigin()) <= r;
}
