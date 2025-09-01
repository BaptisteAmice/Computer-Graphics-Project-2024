#include "./../include/CubeRenderable.hpp"
#include "./../include/gl_helper.hpp"
#include "./../include/log.hpp"
#include "./../include/Utils.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>


CubeRenderable::CubeRenderable(ShaderProgramPtr shaderProgram)
  : Renderable(shaderProgram), m_vBuffer(0)
{
	// Build the geometry : cube
	m_positions = {
        // Front face
        glm::vec3(-1, -1,  1), glm::vec3(1, -1,  1), glm::vec3(1,  1,  1),
        glm::vec3(-1, -1,  1), glm::vec3(1,  1,  1), glm::vec3(-1,  1,  1),

        // Back face
        glm::vec3(1, -1, -1), glm::vec3(-1, -1, -1), glm::vec3(-1,  1, -1),
        glm::vec3(1, -1, -1), glm::vec3(-1,  1, -1), glm::vec3(1,  1, -1),

        // Left face
        glm::vec3(-1, -1, -1), glm::vec3(-1, -1,  1), glm::vec3(-1,  1,  1),
        glm::vec3(-1, -1, -1), glm::vec3(-1,  1,  1), glm::vec3(-1,  1, -1),

        // Right face
        glm::vec3(1, -1,  1), glm::vec3(1, -1, -1), glm::vec3(1,  1, -1),
        glm::vec3(1, -1,  1), glm::vec3(1,  1, -1), glm::vec3(1,  1,  1),

        // Top face
        glm::vec3(-1,  1,  1), glm::vec3(1,  1,  1), glm::vec3(1,  1, -1),
        glm::vec3(-1,  1,  1), glm::vec3(1,  1, -1), glm::vec3(-1,  1, -1),

        // Bottom face
        glm::vec3(-1, -1, -1), glm::vec3(1, -1, -1), glm::vec3(1, -1,  1),
        glm::vec3(-1, -1, -1), glm::vec3(1, -1,  1), glm::vec3(-1, -1,  1)
    };
	// Add a different color to each triangle
	m_colors = {
		// Front face
		glm::vec3(1, 0, 0), glm::vec3(1, 0, 0), glm::vec3(1, 0, 0),
		glm::vec3(1, 1, 0), glm::vec3(1, 1, 0), glm::vec3(1, 1, 0),

		// Back face
		glm::vec3(0, 1, 0), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0),
		glm::vec3(0, 1, 1), glm::vec3(0, 1, 1), glm::vec3(0, 1, 1),

		// Left face
		glm::vec3(0, 0, 1), glm::vec3(0, 0, 1), glm::vec3(0, 0, 1),
		glm::vec3(1, 0, 1), glm::vec3(1, 0, 1), glm::vec3(1, 0, 1),

		// Right face
		glm::vec3(1, 1, 0), glm::vec3(1, 1, 0), glm::vec3(1, 1, 0),
		glm::vec3(1, 1, 1), glm::vec3(1, 1, 1), glm::vec3(1, 1, 1),

		// Top face
		glm::vec3(0, 1, 1), glm::vec3(0, 1, 1), glm::vec3(0, 1, 1),
		glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, 0),

		// Bottom face
		glm::vec3(1, 0, 1), glm::vec3(1, 0, 1), glm::vec3(1, 0, 1),
		glm::vec3(0.5, 0.5, 1), glm::vec3(0.5, 0.5, 1), glm::vec3(0.5, 0.5, 1)

	};

	// Set the model matrix to identity
	m_model = glm::mat4(1.0);

	//Create buffers
	// Create a new buffer identifier
	// (This is the "name" of a pointer variable on the GPU)
	glGenBuffers(1, &m_vBuffer); //vertices

	//Activate buffer and send data to the graphics card
	// Bind the buffer to the GL_ARRAY_BUFFER binding point
	// (This is a place to perform vertex attributes operations)
	glBindBuffer(GL_ARRAY_BUFFER, m_vBuffer);
	
	// Transfer data to our new buffer thanks to this binding point
	// This function resize the buffer to the requested side
	glBufferData(GL_ARRAY_BUFFER, m_positions.size()*sizeof(glm::vec3), m_positions.data(), GL_STATIC_DRAW);

	//buffer for colors
	glGenBuffers(1, &m_cBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer);
	glBufferData(GL_ARRAY_BUFFER, m_colors.size()*sizeof(glm::vec3), m_colors.data(), GL_STATIC_DRAW);
}

void CubeRenderable::do_draw()
{
	// Get the identifier ( location ) of the uniform modelMat in the shader program
	int modelLocation = m_shaderProgram->getUniformLocation("modelMat");
	// Send the data corresponding to this identifier on the GPU
	glUniformMatrix4fv( modelLocation , 1, GL_FALSE , glm::value_ptr( m_model ));

	// Get the identifier of the attribute vPosition in the shader program
	int positionLocation = m_shaderProgram->getAttributeLocation("vPosition");
	// Activate the attribute array at this location
	glEnableVertexAttribArray( positionLocation );
	// Bind the position buffer on the GL_ARRAY_BUFFER target
	glBindBuffer( GL_ARRAY_BUFFER , m_vBuffer );
	// Specify the location and the format of the vertex position attribute
	glVertexAttribPointer( positionLocation, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	// Send vertex colors to the shader
	int colorLocation = m_shaderProgram->getAttributeLocation("vColor");
	glEnableVertexAttribArray(colorLocation);
	glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer);
	glVertexAttribPointer(colorLocation, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	// Draw the triangles
	glDrawArrays( GL_TRIANGLES, 0, m_positions.size());

	// Release the vertex attribute array
	glDisableVertexAttribArray( positionLocation );
	glDisableVertexAttribArray(colorLocation);
}

CubeRenderable::~CubeRenderable()
{
    glcheck(glDeleteBuffers(1, &m_vBuffer));
	glcheck(glDeleteBuffers(1, &m_cBuffer));
}
