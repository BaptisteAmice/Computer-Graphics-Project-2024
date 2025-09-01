#include <Viewer.hpp>
#include <glm/glm.hpp>
# include "./../include/ShaderProgram.hpp"
# include "./../include/FrameRenderable.hpp"
# include "./../include/CubeRenderable.hpp"
# include "./../include/IndexedCubeRenderable.hpp"




#define SCR_WIDTH 1024
#define SCR_HEIGHT 768

int main( int argc, char* argv[] )
{
	// Stage 1: Create the window and its OpenGL context
    glm::vec4 background_color = glm::vec4(0.8,0.8,0.8,1.0);
	Viewer viewer(SCR_WIDTH, SCR_HEIGHT, background_color);

	// Stage 2: Load resources like shaders, meshes... and make them part of the virtual scene
	
	// Shader program instantiation
	// Path to the vertex shader glsl code
	std::string vShader = "./../../sfmlGraphicsPipeline/shaders/defaultVertex.glsl";
	// Path to the fragment shader glsl code
	std::string fShader = "./../../sfmlGraphicsPipeline/shaders/defaultFragment.glsl";
	// Compile and link the shaders into a program
	ShaderProgramPtr defaultShader = std::make_shared<ShaderProgram>(vShader, fShader);
	// Add the shader program to the Viewer
	viewer.addShaderProgram(defaultShader);

	
	// When instantiating a renderable ,
	// you must specify the shader program used to draw it .
	FrameRenderablePtr frame = std::make_shared<FrameRenderable>(defaultShader);
	viewer.addRenderable(frame);

	// Instantiate a IndexedCubeRenderable while specifying its shader program
	IndexedCubeRenderablePtr indexedCube = std::make_shared<IndexedCubeRenderable>(defaultShader);
	// Add the renderable to the Viewer
	viewer.addRenderable ( indexedCube );


	// Instantiate a cubeRenderable while specifying its shader program
	CubeRenderablePtr cube = std::make_shared<CubeRenderable>(defaultShader);
	// Add the renderable to the Viewer
	viewer.addRenderable ( cube );

	// Apply translation to the cube (move it to the left)
	glm::mat4 cubeTransform = glm::translate(glm::mat4(1.0), glm::vec3(-2.0, 0.0, 0.0));
	cube->setModelMatrix(cubeTransform);

	// Apply rotation and scaling to the indexed cube
	glm::mat4 indexedCubeTransform = glm::rotate(glm::mat4(1.0), glm::radians(45.0f), glm::vec3(0.0, 1.0, 0.0));
	indexedCubeTransform = glm::scale(indexedCubeTransform, glm::vec3(0.5, 0.5, 0.5));
	indexedCube->setModelMatrix(indexedCubeTransform);

	// Stage 3: Our program loop
	while( viewer.isRunning() )
	{
	    viewer.handleEvent(); 	// user interactivity (keyboard/mouse)
	    viewer.draw();		// rasterization (write in framebuffer)
	    viewer.display();		// refresh window
	}
	
	return EXIT_SUCCESS;
}

