#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window, GLfloat vector3f[3], float deltaTime);
void createRotationYMatrix(GLfloat matrix[16], float angleDegrees);
void createTranslationMatrix(GLfloat matrix[16], float tx, float ty, float tz);
void multiplyMatrix4(const GLfloat a[16], const GLfloat b[16], GLfloat out[16]);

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

	GLfloat rotationMatrix[16], translationMatrix[16], modelMatrix[16];
	GLfloat vector3f[3] = { 0.0f, 0.0f, 0.0f };
	float lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window)) {
		float currentTime = glfwGetTime();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		processInput(window, vector3f, deltaTime);

		float angleDeg = currentTime * 90.0f;
		createRotationYMatrix(rotationMatrix, angleDeg);
		createTranslationMatrix(translationMatrix,
								vector3f[0], vector3f[1], vector3f[2]);
		multiplyMatrix4(translationMatrix, rotationMatrix, modelMatrix);

		glUseProgram(programID);
		GLuint transformLoc = glGetUniformLocation(programID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, modelMatrix);


		float greenValue = sin(currentTime) * 0.5f + 0.5f;
		GLint colorLoc = glGetUniformLocation(programID, "ourColor");
		glUniform4f(colorLoc, 0.0f, greenValue, 0.0f, 1.0f);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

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


void processInput(GLFWwindow *window, GLfloat vector3f[3], float deltaTime)
{
    const float speed = 1.0f;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        vector3f[0] -= speed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        vector3f[0] += speed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        vector3f[1] += speed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        vector3f[1] -= speed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void multiplyMatrix4(const GLfloat a[16], const GLfloat b[16], GLfloat out[16])
{
    for(int row = 0; row < 4; ++row) {
        for(int col = 0; col < 4; ++col) {
            out[col + row*4] = 
                a[row*4 + 0] * b[col + 0] +
                a[row*4 + 1] * b[col + 4] +
                a[row*4 + 2] * b[col + 8] +
                a[row*4 + 3] * b[col + 12];
        }
    }
}


void createTranslationMatrix(GLfloat matrix[16], float tx, float ty, float tz)
{
	matrix[0] = 1.0f;  matrix[4] = 0.0f;  matrix[8] = 0.0f;  matrix[12] = tx;
    matrix[1] = 0.0f;  matrix[5] = 1.0f;  matrix[9] = 0.0f;  matrix[13] = ty;
    matrix[2] = 0.0f;  matrix[6] = 0.0f;  matrix[10] = 1.0f; matrix[14] = tz;
    matrix[3] = 0.0f;  matrix[7] = 0.0f;  matrix[11] = 0.0f; matrix[15] = 1.0f;
}

void createRotationYMatrix(GLfloat matrix[16], float angleDegrees)
{
	float angleRadians = angleDegrees * (M_PI / 360.0f);
	float cosTheta = std::cos(angleRadians);
	float sinTheta = std::sin(angleRadians);

	matrix[0] = cosTheta;  matrix[4] = 0.0f;    matrix[8] = sinTheta;   matrix[12] = 0.0f;
	matrix[1] = 0.0f;     matrix[5] = 1.0f;    matrix[9] = 0.0f;       matrix[13] = 0.0f;
	matrix[2] = -sinTheta; matrix[6] = 0.0f;    matrix[10] = cosTheta;  matrix[14] = 0.0f;
	matrix[3] = 0.0f;     matrix[7] = 0.0f;    matrix[11] = 0.0f;      matrix[15] = 1.0f;
}

// Il est conseillé d’effectuer d’abord les mises à l’échelle, puis les rotations et enfin les translations.

