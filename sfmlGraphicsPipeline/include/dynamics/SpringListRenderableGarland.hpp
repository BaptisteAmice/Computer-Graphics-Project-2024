#ifndef SPRING_LIST_RENDERABLE_GARLAND_HPP
#define SPRING_LIST_RENDERABLE_GARLAND__HPP

#include "../MeshRenderable.hpp"
#include "SpringForceField.hpp"
#include <list>
#include <vector>


/**@brief Render a collection of springs.
 *
 * Render a set of springs on screen as a list of triangles.
 */
class SpringListRenderableGarland : public MeshRenderable
{
public:
    ~SpringListRenderableGarland();
    /**@brief Build a renderable to render a list of springs.
     *
     * Build a new renderable to render a list of springs.
     * @param program The shader program used to render the springs.
     * @param springForceFields The set of springs force fields that model
     * the springs we want to render.
     */
    SpringListRenderableGarland( ShaderProgramPtr program, std::list<SpringForceFieldPtr>& springForceFields );
    void set_color(std::string color);

protected:
    void do_draw();
    void generate_random_colors();
    
private:
    void update_spring_positions();

    std::list<SpringForceFieldPtr> m_springForceFields;
};

typedef std::shared_ptr<SpringListRenderableGarland> SpringListRenderableGarlandePtr;

#endif // SPRING_LIST_RENDERABLE_HPP

