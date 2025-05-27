#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);
void createRotationYMatrix(GLfloat matrix[16], float angleDegrees);

int	main()
{	
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "42 scop", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glViewport(0, 0, 800, 600);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	static const GLfloat vertices[] = {
		-0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f
	};

	GLuint VAO; // Vertex Array Object (VAO)
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);


	GLuint vertexbuffer; // Vertex Buffer Object (VBO)
	glGenBuffers(1, &vertexbuffer);
	glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3* sizeof(float)));
	glEnableVertexAttribArray(1);
	GLuint programID = LoadShaders("vertex.shader", "fragment.shader");
	
	GLfloat rotationMatrix[16];
	
	while(!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		processInput(window); // input
		
		// *********** Rendering Here ***************
		
		glUseProgram(programID);

		float timeValue = glfwGetTime();
		float greenValue = sin(timeValue)/ 2.0f + 0.5f;
		createRotationYMatrix(rotationMatrix, 90.0f * greenValue);
		unsigned int transformLoc = glGetUniformLocation(programID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, rotationMatrix);
		int vertexColorLocation = glGetUniformLocation(programID, "ourColor");
		glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		// *******************************************
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	(void)window;
	glViewport(0, 0, width, height);
} 

void processInput(GLFWwindow *window)
{
	if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}


void createRotationYMatrix(GLfloat matrix[16], float angleDegrees) {
	float angleRadians = angleDegrees * (M_PI / 180.0f);
	float cosTheta = std::cos(angleRadians);
	float sinTheta = std::sin(angleRadians);

	matrix[0] = cosTheta;  matrix[4] = 0.0f;    matrix[8] = sinTheta;   matrix[12] = 0.0f;
	matrix[1] = 0.0f;     matrix[5] = 1.0f;    matrix[9] = 0.0f;       matrix[13] = 0.0f;
	matrix[2] = -sinTheta; matrix[6] = 0.0f;    matrix[10] = cosTheta;  matrix[14] = 0.0f;
	matrix[3] = 0.0f;     matrix[7] = 0.0f;    matrix[11] = 0.0f;      matrix[15] = 1.0f;
}
