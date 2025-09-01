#include "./../../include/dynamics/EulerExplicitSolver.hpp"

EulerExplicitSolver::EulerExplicitSolver()
{

}

EulerExplicitSolver::~EulerExplicitSolver()
{

}

void EulerExplicitSolver::do_solve(const float& dt, std::vector<ParticlePtr>& particles)
{
    for(ParticlePtr p : particles)
    {
        if(!p->isFixed())
        {
            //Explicit euler solver            
            glm::vec3 newVelocity = p->getVelocity() + 1/(p->getMass()) * dt * p->getForce();
            glm::vec3 newPosition = p->getPosition() + dt * newVelocity;

            p->setVelocity(newVelocity);
            p->setPosition(newPosition);
        }
    }
}
