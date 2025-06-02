#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include <cmath>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <cfloat>      // FLT_MAX
#include <algorithm>   // std::min, std::max
#include <cmath>       // std::sin, std::cos, M_PI
#ifndef M_PI           // secours pour MSVC
#define M_PI 3.14159265358979323846
#endif

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window, GLfloat vector3f[3], float deltaTime);
void createRotationYMatrix(GLfloat matrix[16], float angleDegrees);
void createTranslationMatrix(GLfloat matrix[16], float tx, float ty, float tz);
void multiplyMatrix4(const GLfloat a[16], const GLfloat b[16], GLfloat out[16]);
void createScaleMatrix(GLfloat m[16], float s);
void createPerspectiveMatrix(GLfloat m[16],
                             float fovDeg, float aspect,
                             float zNear, float zFar);
void setIdentity(GLfloat m[16]);
void loadObjFile(const std::string& filename,
                 std::vector<GLfloat>& vertices,
                 std::vector<GLuint>&  indices);
void computeBounds(const std::vector<GLfloat>& v, float minV[3], float maxV[3]);
void createLookAtMatrix(GLfloat m[16],
                        float eyeX,float eyeY,float eyeZ,
                        float cenX,float cenY,float cenZ,
                        float upX,float upY,float upZ);
	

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

	std::vector<GLfloat> vertices;
	std::vector<GLuint>  indices;
	loadObjFile("42.obj", vertices, indices);

	// boîte + normalisation
	float minB[3], maxB[3];
	computeBounds(vertices, minB, maxB);
	float maxExtent = std::max({maxB[0]-minB[0],
								maxB[1]-minB[1],
								maxB[2]-minB[2]});
	float scale     = 2.0f / maxExtent;           // tient dans [-1;1]
	float center[3] = {(minB[0]+maxB[0])*0.5f,
					(minB[1]+maxB[1])*0.5f,
					(minB[2]+maxB[2])*0.5f};

	GLuint VAO,VBO,EBO;
	glGenVertexArrays(1,&VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1,&VBO);
	glBindBuffer(GL_ARRAY_BUFFER,VBO);
	glBufferData(GL_ARRAY_BUFFER,
				vertices.size()*sizeof(GLfloat),
				vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float),(void*)0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1,&EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
				indices.size()*sizeof(GLuint),
				indices.data(),GL_STATIC_DRAW);

	GLuint programID = LoadShaders("vertex.shader","fragment.shader");
	glUseProgram(programID);

	// -- matrices fixes : proj + view
	GLfloat proj[16], view[16];
	int w,h; glfwGetFramebufferSize(window,&w,&h);
	createPerspectiveMatrix(proj, 45.0f, (float)w/h, 0.1f, 100.0f);
	createLookAtMatrix(view, 0.0f,0.0f,5.0f,   // eye
							0.0f,0.0f,0.0f,   // center
							0.0f,1.0f,0.0f);  // up
	glUniformMatrix4fv(glGetUniformLocation(programID,"proj"),1,GL_FALSE,proj);
	glUniformMatrix4fv(glGetUniformLocation(programID,"view"),1,GL_FALSE,view);

	// -----------------------------------------------------------
	// 4. Boucle            (model = S * T * R  NOTE ordre col-major)
	// -----------------------------------------------------------
	GLfloat S[16], T[16], R[16], ST[16], model[16];
	float    lastTime = glfwGetTime();

	while(!glfwWindowShouldClose(window))
	{
		float cur = glfwGetTime(), dt = cur - lastTime; lastTime = cur;
		(void)dt;
		glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

		// ---- matrices modèle ----
		createScaleMatrix(S, scale);
		createTranslationMatrix(T, -center[0], -center[1], -center[2]);
		createRotationYMatrix(R, cur * 90.0f);   // 90°/s
		multiplyMatrix4(S, T, ST);               // ST = S* T
		multiplyMatrix4(R, ST, model);           // model = R * S * T

		glUniformMatrix4fv(glGetUniformLocation(programID, "model") 1, GL_FALSE, model);

		// ---- couleur pulsante ----
		float g = std::sin(cur)*0.5f+0.5f;
		glUniform4f(glGetUniformLocation(programID,"ourColor"),0.f,g,0.f,1.f);

		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES,
					static_cast<GLsizei>(indices.size()),
					GL_UNSIGNED_INT,nullptr);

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

void loadObjFile(const std::string& filename,
                 std::vector<GLfloat>& vertices,
                 std::vector<GLuint>&  indices)
{
    std::ifstream in(filename);
    if (!in) { std::cerr<<"✖ "<<filename<<"\n"; return; }

    std::vector<float> tmp;            // positions x y z
    std::string line;
    while (std::getline(in,line))
    {
        std::istringstream iss(line);  std::string tag; iss>>tag;
        if (tag=="v") {
            float x,y,z; iss>>x>>y>>z;
            tmp.insert(tmp.end(),{x,y,z});
        }
        else if (tag=="f") {
            std::vector<int> face;
            std::string tok;
            while (iss>>tok) {
                int idx = std::stoi(tok.substr(0,tok.find('/'))) - 1;
                face.push_back(idx);
            }
            // fan triangulation
            for (size_t i=1;i+1<face.size();++i) {
                indices.push_back(face[0]);
                indices.push_back(face[i]);
                indices.push_back(face[i+1]);
            }
        }
    }
    vertices.swap(tmp);
}



void setIdentity(GLfloat m[16])
{
    for (int i = 0; i < 16; ++i) m[i] = 0.0f;
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

void createScaleMatrix(GLfloat m[16], float s)
{
    setIdentity(m);
    m[0] = m[5] = m[10] = s;
}

void createPerspectiveMatrix(GLfloat m[16],
                             float fovDeg, float aspect,
                             float zNear, float zFar)
{
    float f = 1.0f / std::tan(fovDeg * M_PI / 360.0f);  // = cot(fov/2)
    setIdentity(m);
    m[0]  =  f / aspect;
    m[5]  =  f;
    m[10] = (zFar + zNear) / (zNear - zFar);
    m[11] = -1.0f;
    m[14] = (2.0f * zFar * zNear) / (zNear - zFar);
    m[15] = 0.0f;
}

void createLookAtMatrix(GLfloat m[16],
                        float eyeX,float eyeY,float eyeZ,
                        float cenX,float cenY,float cenZ,
                        float upX,float upY,float upZ)
{
    float fx = cenX - eyeX, fy = cenY - eyeY, fz = cenZ - eyeZ;
    float rl = 1.0f / std::sqrt(fx*fx + fy*fy + fz*fz);
    fx *= rl; fy *= rl; fz *= rl;

    // up normalisé
    float rlUp = 1.0f / std::sqrt(upX*upX + upY*upY + upZ*upZ);
    upX *= rlUp; upY *= rlUp; upZ *= rlUp;

    // s = f × up
    float sx = fy*upZ - fz*upY;
    float sy = fz*upX - fx*upZ;
    float sz = fx*upY - fy*upX;
    rl = 1.0f / std::sqrt(sx*sx + sy*sy + sz*sz);
    sx *= rl; sy *= rl; sz *= rl;

    // u = s × f
    float ux = sy*fz - sz*fy;
    float uy = sz*fx - sx*fz;
    float uz = sx*fy - sy*fx;

    setIdentity(m);
    m[0] =  sx;  m[4] =  ux;  m[8]  = -fx;
    m[1] =  sy;  m[5] =  uy;  m[9]  = -fy;
    m[2] =  sz;  m[6] =  uz;  m[10] = -fz;

    // translation
    m[12] = -(sx*eyeX + sy*eyeY + sz*eyeZ);
    m[13] = -(ux*eyeX + uy*eyeY + uz*eyeZ);
    m[14] =  (fx*eyeX + fy*eyeY + fz*eyeZ);  // note le signe
}

void computeBounds(const std::vector<GLfloat>& v, float minV[3], float maxV[3])
{
    minV[0]=minV[1]=minV[2]=  FLT_MAX;
    maxV[0]=maxV[1]=maxV[2]= -FLT_MAX;
    for (size_t i=0;i<v.size();i+=3){
        minV[0]=std::min(minV[0],v[i  ]);
        minV[1]=std::min(minV[1],v[i+1]);
        minV[2]=std::min(minV[2],v[i+2]);
        maxV[0]=std::max(maxV[0],v[i  ]);
        maxV[1]=std::max(maxV[1],v[i+1]);
        maxV[2]=std::max(maxV[2],v[i+2]);
    }
}
