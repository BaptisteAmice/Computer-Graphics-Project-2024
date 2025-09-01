#include <Viewer.hpp>
#include <ShaderProgram.hpp>
#include <FrameRenderable.hpp>
#include <HierarchicalRenderable.hpp>
#include <CylinderMeshRenderable.hpp>
#include <MeshRenderable.hpp>
#include <SphereMeshRenderable.hpp>
#include <CubeMeshRenderable.hpp>

void initialize_scene( Viewer& viewer )
{
	ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");

	viewer.addShaderProgram( flatShader );
	
	//Frame
	FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
	viewer.addRenderable(frame);

	// Add an hierarchical structure of 3D objects.
	// Create renderables
	std::shared_ptr<CylinderMeshRenderable>root = std::make_shared<CylinderMeshRenderable>(flatShader, false);
	root->setLocalTransform(GeometricTransformation(glm::vec3(), glm::quat(), glm::vec3(0.1, 1, 0.1)).toMatrix());

	//ajoute sphere pour articulation
	auto sphere = std::make_shared<SphereMeshRenderable>(flatShader, false);
	//sa position est a 1 (longueur du cylindre), vers le haut
	sphere->setGlobalTransform(getTranslationMatrix(0, 1, 0) * getScaleMatrix(0.1));
	HierarchicalRenderable::addChild(root, sphere);
	
	std :: shared_ptr < CylinderMeshRenderable > branch1 = std ::
	make_shared < CylinderMeshRenderable >( flatShader , false ) ;

	branch1->setLocalTransform(GeometricTransformation(glm::vec3(0,1,0), glm::quat(), glm::vec3(0.07, 1, 0.07)).toMatrix());
	//rotate it
	branch1->setLocalTransform(getRotationMatrix(0.5, 1, 0, 0) * branch1->getLocalTransform());
	//move to compensate for the rotation
	branch1->setLocalTransform(getTranslationMatrix(0, 0, -0.5) * branch1->getLocalTransform());

	HierarchicalRenderable::addChild(root, branch1);

	std :: shared_ptr < CylinderMeshRenderable > branch2 = std ::
	make_shared < CylinderMeshRenderable >( flatShader , false ) ;

	branch2->setLocalTransform(GeometricTransformation(glm::vec3(0,1,0), glm::quat(), glm::vec3(0.07, 1, 0.07)).toMatrix());
	//rotate it
	branch2->setLocalTransform(getRotationMatrix(-0.5, 1, 0, 0) * branch2->getLocalTransform());
	//move to compensate for the rotation
	branch2->setLocalTransform(getTranslationMatrix(0, 0, 0.5) * branch2->getLocalTransform());

	HierarchicalRenderable::addChild(root, branch2);


	
	// Add the root of the hierarchy to the viewer
	viewer . addRenderable ( root ) ;

	//rotate root and its children globally
	root->setGlobalTransform(getRotationMatrix(0.5, 0, 0, 1) * root->getGlobalTransform());

}

int main() 
{
	Viewer viewer(1280,720);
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
