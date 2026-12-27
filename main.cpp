#include <algorithm>
#include <cfloat>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window, GLfloat vector3f[3], float deltaTime);
bool loadObjFile(const std::string& filename,
				std::vector<GLfloat>& vertices,
				std::vector<GLuint>& indices);
void computeBounds(const std::vector<GLfloat>& v, float minV[3], float maxV[3]);
void setIdentity(GLfloat m[16]);
void multiplyMatrix4(const GLfloat a[16], const GLfloat b[16], GLfloat out[16]);
void createScaleMatrix(GLfloat m[16], float s);
void createTranslationMatrix(GLfloat m[16], float tx, float ty, float tz);
void createRotationYMatrix(GLfloat m[16], float angleDegrees);
void createPerspectiveMatrix(GLfloat m[16],
							float fovDeg, float aspect,
							float zNear, float zFar);
void createLookAtMatrix(GLfloat m[16],
						float eyeX, float eyeY, float eyeZ,
						float cenX, float cenY, float cenZ,
						float upX, float upY, float upZ);


int	main()
{
	std::vector<GLfloat> vertices;
	std::vector<GLuint> indices;
	if (!loadObjFile("42.obj", vertices, indices))
		return -1;

	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "42 scop", nullptr, nullptr);
	if (window == nullptr)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// boîte + normalisation
	float minB[3], maxB[3];
	computeBounds(vertices, minB, maxB);
	float maxExtent = std::max({maxB[0] - minB[0],
								maxB[1] - minB[1],
								maxB[2] - minB[2]});
	float scale = 2.0f / maxExtent;	// tient dans [-1;1]
	float center[3] = {(minB[0] + maxB[0]) * 0.5f,
						(minB[1] + maxB[1]) * 0.5f,
						(minB[2] + maxB[2]) * 0.5f};

	GLuint VAO, VBO, EBO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER,
				vertices.size() * sizeof(GLfloat),
				vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), nullptr);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
				indices.size() * sizeof(GLuint),
				indices.data(), GL_STATIC_DRAW);

	GLuint programID = LoadShaders("vertex.shader", "fragment.shader");
	if (programID == 0)
	{
		glfwTerminate();
		return -1;
	}
	glUseProgram(programID);
	GLint modelLoc = glGetUniformLocation(programID, "model");
	GLint colorLoc = glGetUniformLocation(programID, "ourColor");

	// matrices fixes : proj + view
	GLfloat proj[16], view[16];
	int w, h;
	glfwGetFramebufferSize(window, &w, &h);
	glViewport(0, 0, w, h);
	createPerspectiveMatrix(proj, 45.0f, static_cast<float>(w) / h, 0.1f, 100.0f);
	createLookAtMatrix(view, 0.0f, 0.0f, 5.0f,	// eye
							0.0f, 0.0f, 0.0f,	// center
							0.0f, 1.0f, 0.0f);	// up
	glUniformMatrix4fv(glGetUniformLocation(programID, "proj"), 1, GL_FALSE, proj);
	glUniformMatrix4fv(glGetUniformLocation(programID, "view"), 1, GL_FALSE, view);

	// centrage + mise à l'échelle : ne change pas pendant la boucle
	GLfloat S[16], C[16], SC[16];
	createScaleMatrix(S, scale);
	createTranslationMatrix(C, -center[0], -center[1], -center[2]);
	multiplyMatrix4(S, C, SC);

	GLfloat R[16], T[16], RSC[16], model[16];
	GLfloat vector3f[3] = {0.0f, 0.0f, 0.0f};
	float lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window))
	{
		float currentTime = glfwGetTime();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		processInput(window, vector3f, deltaTime);

		glClear(GL_COLOR_BUFFER_BIT);

		// model = T * R * S * C
		createRotationYMatrix(R, currentTime * 90.0f);	// 90°/s
		createTranslationMatrix(T, vector3f[0], vector3f[1], vector3f[2]);
		multiplyMatrix4(R, SC, RSC);
		multiplyMatrix4(T, RSC, model);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model);

		// couleur pulsante
		float greenValue = std::sin(currentTime) * 0.5f + 0.5f;
		glUniform4f(colorLoc, 0.0f, greenValue, 0.0f, 1.0f);

		glDrawElements(GL_TRIANGLES,
					static_cast<GLsizei>(indices.size()),
					GL_UNSIGNED_INT, nullptr);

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

bool loadObjFile(const std::string& filename,
				std::vector<GLfloat>& vertices,
				std::vector<GLuint>& indices)
{
	std::ifstream in(filename);
	if (!in)
	{
		std::cerr << "Failed to open " << filename << std::endl;
		return false;
	}

	std::string line;
	while (std::getline(in, line))
	{
		std::istringstream iss(line);
		std::string tag;
		iss >> tag;
		if (tag == "v")
		{
			float x, y, z;
			iss >> x >> y >> z;
			vertices.insert(vertices.end(), {x, y, z});
		}
		else if (tag == "f")
		{
			std::vector<GLuint> face;
			std::string tok;
			while (iss >> tok)
				face.push_back(std::stoi(tok.substr(0, tok.find('/'))) - 1);

			// triangulation en éventail
			for (size_t i = 1; i + 1 < face.size(); ++i)
				indices.insert(indices.end(), {face[0], face[i], face[i + 1]});
		}
	}
	if (vertices.empty() || indices.empty())
	{
		std::cerr << "No geometry in " << filename << std::endl;
		return false;
	}
	return true;
}

void computeBounds(const std::vector<GLfloat>& v, float minV[3], float maxV[3])
{
	for (int axis = 0; axis < 3; ++axis)
	{
		minV[axis] = FLT_MAX;
		maxV[axis] = -FLT_MAX;
	}
	for (size_t i = 0; i < v.size(); ++i)
	{
		minV[i % 3] = std::min(minV[i % 3], v[i]);
		maxV[i % 3] = std::max(maxV[i % 3], v[i]);
	}
}

// Les matrices sont en column-major (comme OpenGL) : m[col * 4 + row]

void setIdentity(GLfloat m[16])
{
	for (int i = 0; i < 16; ++i)
		m[i] = 0.0f;
	m[0] = m[5] = m[10] = m[15] = 1.0f;
}

// out = a * b
void multiplyMatrix4(const GLfloat a[16], const GLfloat b[16], GLfloat out[16])
{
	for (int col = 0; col < 4; ++col)
	{
		for (int row = 0; row < 4; ++row)
		{
			out[col * 4 + row] =
				a[row + 0] * b[col * 4 + 0] +
				a[row + 4] * b[col * 4 + 1] +
				a[row + 8] * b[col * 4 + 2] +
				a[row + 12] * b[col * 4 + 3];
		}
	}
}

void createScaleMatrix(GLfloat m[16], float s)
{
	setIdentity(m);
	m[0] = m[5] = m[10] = s;
}

void createTranslationMatrix(GLfloat m[16], float tx, float ty, float tz)
{
	setIdentity(m);
	m[12] = tx;
	m[13] = ty;
	m[14] = tz;
}

void createRotationYMatrix(GLfloat m[16], float angleDegrees)
{
	float angleRadians = angleDegrees * (M_PI / 180.0f);
	float cosTheta = std::cos(angleRadians);
	float sinTheta = std::sin(angleRadians);

	setIdentity(m);
	m[0] = cosTheta;	m[8] = sinTheta;
	m[2] = -sinTheta;	m[10] = cosTheta;
}

void createPerspectiveMatrix(GLfloat m[16],
							float fovDeg, float aspect,
							float zNear, float zFar)
{
	float f = 1.0f / std::tan(fovDeg * M_PI / 360.0f);	// = cot(fov/2)

	setIdentity(m);
	m[0] = f / aspect;
	m[5] = f;
	m[10] = (zFar + zNear) / (zNear - zFar);
	m[11] = -1.0f;
	m[14] = (2.0f * zFar * zNear) / (zNear - zFar);
	m[15] = 0.0f;
}

void createLookAtMatrix(GLfloat m[16],
						float eyeX, float eyeY, float eyeZ,
						float cenX, float cenY, float cenZ,
						float upX, float upY, float upZ)
{
	// f = direction de la caméra, normalisée
	float fx = cenX - eyeX, fy = cenY - eyeY, fz = cenZ - eyeZ;
	float rl = 1.0f / std::sqrt(fx * fx + fy * fy + fz * fz);
	fx *= rl; fy *= rl; fz *= rl;

	// s = f × up, normalisé
	float sx = fy * upZ - fz * upY;
	float sy = fz * upX - fx * upZ;
	float sz = fx * upY - fy * upX;
	rl = 1.0f / std::sqrt(sx * sx + sy * sy + sz * sz);
	sx *= rl; sy *= rl; sz *= rl;

	// u = s × f
	float ux = sy * fz - sz * fy;
	float uy = sz * fx - sx * fz;
	float uz = sx * fy - sy * fx;

	setIdentity(m);
	m[0] = sx;	m[4] = sy;	m[8] = sz;
	m[1] = ux;	m[5] = uy;	m[9] = uz;
	m[2] = -fx;	m[6] = -fy;	m[10] = -fz;

	// translation
	m[12] = -(sx * eyeX + sy * eyeY + sz * eyeZ);
	m[13] = -(ux * eyeX + uy * eyeY + uz * eyeZ);
	m[14] = fx * eyeX + fy * eyeY + fz * eyeZ;
}
