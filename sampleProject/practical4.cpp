#include <ShaderProgram.hpp>
#include <Viewer.hpp>

#include <CylinderMeshRenderable.hpp>
#include <FrameRenderable.hpp>
#include <GeometricTransformation.hpp>
#include <iostream>
#include <iomanip>

void movingTree(Viewer& viewer);
void movingCylinder(Viewer& viewer);

void initialize_scene( Viewer& viewer )
{
    //movingCylinder(viewer);
    movingTree(viewer);
}

int main() 
{
    glm::vec4 background_color(0.7,0.7,0.7,1);
	Viewer viewer(1280,720, background_color);
	initialize_scene(viewer);

	while( viewer.isRunning() )
	{
		viewer.handleEvent();
		viewer.animate();
		viewer.draw();
		viewer.display();
	}	

	return EXIT_SUCCESS;
}

void movingCylinder( Viewer& viewer )
{
    //Add shader
    ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl", 
                                                                    "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");
    viewer.addShaderProgram( flatShader );

    //Frame
    FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
    viewer.addRenderable(frame);

    //Animated cylinder
    auto cylinder = std::make_shared<CylinderMeshRenderable>(flatShader, false);
    cylinder->setGlobalTransform(glm::mat4(1.0));

    //Keyframes on parent transformation
    cylinder->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.0, 0.0}, glm::quat(), glm::vec3{0.1, 0.1, 0.1}), 0.0);
    cylinder->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{5.0, 0.0, 0.0}, glm::quat(), glm::vec3{0.1, 0.1, 0.1}), 1.0);
    cylinder->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{5.0, 0.0, 0.0}, glm::quat(), glm::vec3{0.5, 0.5, 0.5}), 2.0);
    glm::quat rotation = glm::angleAxis( glm::radians(90.0f), glm::vec3{0.0, 1.0, 0.0});
    cylinder->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{5.0, 0.0, 0.0}, rotation, glm::vec3{0.5, 0.5, 0.5}), 3.0);


    //Keyframes on local transformation
    cylinder->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.0, 0.0}, glm::quat(), glm::vec3{1.0, 1.0, 1.0}), 0.0);
    cylinder->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 5.0, 5.0}, glm::quat(), glm::vec3{1.0, 1.0, 1.0}), 6.0);

    viewer.addRenderable(cylinder);

    viewer.startAnimation();
}

void movingTree( Viewer& viewer )
{
    //Add shader
    ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl", 
                                                                    "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");
    viewer.addShaderProgram( flatShader );

    //Frame
    FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
    viewer.addRenderable(frame);

    //Tree modeling:
    //The modeling is hierarchical (setLocalTransform, setGlobalTransform)
    //The animation is hierarchical too (addGlobalTransformKeyframe, addLocalTransformKeyframe)

    //Create and animate the main branch 
    CylinderMeshRenderablePtr root = std::make_shared<CylinderMeshRenderable>(flatShader, false);
    glm::vec3 rootScale = glm::vec3{0.2, 1.0, 0.2};
    root->setLocalTransform( GeometricTransformation( glm::vec3{}, glm::quat(), rootScale).toMatrix() );
    root->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{}, glm::quat(), rootScale), 0.0);
    glm::quat maxRotation = glm::angleAxis( glm::radians(360.0f), glm::vec3{0.0, 1.0, 0.0});
    glm::quat oneThirdRotation = glm::angleAxis( glm::radians(120.0f), glm::vec3{0.0, 1.0, 0.0});
    glm::quat twoThirdROtation = glm::angleAxis( glm::radians(240.0f), glm::vec3{0.0, 1.0, 0.0});
    root->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.0, 0.0}, maxRotation, rootScale), 0.0);
    root->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{}, oneThirdRotation, rootScale), 2.0);
    root->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{}, twoThirdROtation, rootScale), 4.0);
    root->addGlobalTransformKeyframe( GeometricTransformation( glm::vec3{}, maxRotation, rootScale), 6.0);

    //Add and animate a child branch
    CylinderMeshRenderablePtr r1 = std::make_shared<CylinderMeshRenderable>(flatShader, false);

    //rotate it
    glm::quat r1Rotation1 = glm::angleAxis( glm::radians(90.0f), glm::vec3{0.0, 0.0, 1.0});
    glm::quat r1Rotation2 = glm::angleAxis( glm::radians(-90.0f), glm::vec3{0.0, 0.0, 1.0});
	r1->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.8, 0.0}, r1Rotation1, glm::vec3{0.07, 1.0, 0.07}), 0.0);
    r1->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.8, 0.0}, r1Rotation2, glm::vec3{0.07, 1.0, 0.07}), 3.0);
    r1->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.8, 0.0}, r1Rotation1, glm::vec3{0.07, 1.0, 0.07}), 6.0);

    HierarchicalRenderable::addChild( root, r1 );

    //Add and animate a child branch
    CylinderMeshRenderablePtr r2 = std::make_shared<CylinderMeshRenderable>(flatShader, false);
    glm::quat r2Rotation1 = glm::angleAxis( glm::radians(-90.0f), glm::vec3{0.0, 0.2, 0.8});
    glm::quat r2Rotation2 = glm::angleAxis( glm::radians(90.0f), glm::vec3{0.0, 0.2, 0.8});
    r2->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.8, 0.0}, r2Rotation1, glm::vec3{0.07, 1.0, 0.07}), 0.0);
    r2->addLocalTransformKeyframe( GeometricTransformation( glm::vec3{0.0, 0.8, 0.0}, r2Rotation2, glm::vec3{0.07, 1.0, 0.07}), 3.0);

    HierarchicalRenderable::addChild( root, r2 );

    viewer.addRenderable( root );

    viewer.startAnimation();
}