#ifndef SHADER_HPP
#define SHADER_HPP

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <glad/glad.h>

// These functions need an active OpenGL context and glad initialized.

// Returns the shader ID, or 0 on error.
inline GLuint CompileShader(const char* file_path, GLenum type)
{
	std::ifstream ShaderStream(file_path);
	if (!ShaderStream)
	{
		std::cerr << "Failed to open " << file_path << std::endl;
		return 0;
	}
	std::stringstream sstr;
	sstr << ShaderStream.rdbuf();
	std::string ShaderCode = sstr.str();
	const char* SourcePointer = ShaderCode.c_str();

	GLuint ShaderID = glCreateShader(type);
	glShaderSource(ShaderID, 1, &SourcePointer, nullptr);
	glCompileShader(ShaderID);

	GLint Result = GL_FALSE;
	glGetShaderiv(ShaderID, GL_COMPILE_STATUS, &Result);
	if (Result == GL_FALSE)
	{
		GLint InfoLogLength = 0;
		glGetShaderiv(ShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
		std::vector<char> ErrorMessage(InfoLogLength + 1);
		glGetShaderInfoLog(ShaderID, InfoLogLength, nullptr, ErrorMessage.data());
		std::cerr << file_path << " : " << ErrorMessage.data() << std::endl;
		glDeleteShader(ShaderID);
		return 0;
	}
	return ShaderID;
}

// Returns the program ID, or 0 on error.
inline GLuint LoadShaders(const char* vertex_file_path, const char* fragment_file_path)
{
	GLuint VertexShaderID = CompileShader(vertex_file_path, GL_VERTEX_SHADER);
	GLuint FragmentShaderID = CompileShader(fragment_file_path, GL_FRAGMENT_SHADER);
	if (VertexShaderID == 0 || FragmentShaderID == 0)
		return 0;

	GLuint ProgramID = glCreateProgram();
	glAttachShader(ProgramID, VertexShaderID);
	glAttachShader(ProgramID, FragmentShaderID);
	glLinkProgram(ProgramID);
	glDeleteShader(VertexShaderID);
	glDeleteShader(FragmentShaderID);

	GLint Result = GL_FALSE;
	glGetProgramiv(ProgramID, GL_LINK_STATUS, &Result);
	if (Result == GL_FALSE)
	{
		GLint InfoLogLength = 0;
		glGetProgramiv(ProgramID, GL_INFO_LOG_LENGTH, &InfoLogLength);
		std::vector<char> ErrorMessage(InfoLogLength + 1);
		glGetProgramInfoLog(ProgramID, InfoLogLength, nullptr, ErrorMessage.data());
		std::cerr << ErrorMessage.data() << std::endl;
		glDeleteProgram(ProgramID);
		return 0;
	}
	return ProgramID;
}

#endif
