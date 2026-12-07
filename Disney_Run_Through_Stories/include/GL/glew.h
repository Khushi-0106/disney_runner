#ifndef __glew_h__
#define __glew_h__

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN 1
  #endif
  #include <windows.h>
#endif

#include <GL/gl.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GLEW_OK 0
#define GLEW_NO_ERROR 0
#define GLEW_ERROR_NO_GL_VERSION 1
#define GLEW_ERROR_GL_VERSION_10_ONLY 2
#define GLEW_ERROR_GLX_VERSION_11_ONLY 3

typedef unsigned int GLenum;
typedef unsigned int GLbitfield;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef unsigned char GLboolean;
typedef signed char GLbyte;
typedef short GLshort;
typedef unsigned char GLubyte;
typedef unsigned short GLushort;
typedef unsigned long GLulong;
typedef float GLfloat;
typedef float GLclampf;
typedef double GLdouble;
typedef double GLclampd;
typedef void GLvoid;
typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;
typedef ptrdiff_t GLintptr;

#define GL_FALSE 0
#define GL_TRUE 1

/* OpenGL 1.5 - 3.3 Constants */
#define GL_ARRAY_BUFFER                   0x8892
#define GL_ELEMENT_ARRAY_BUFFER           0x8893
#define GL_STATIC_DRAW                    0x88E4
#define GL_DYNAMIC_DRAW                   0x88E8
#define GL_STREAM_DRAW                    0x88E0

#define GL_FRAGMENT_SHADER                0x8B30
#define GL_VERTEX_SHADER                  0x8B31
#define GL_COMPILE_STATUS                 0x8B81
#define GL_LINK_STATUS                    0x8B82
#define GL_INFO_LOG_LENGTH                0x8B84

#define GL_TEXTURE0                       0x84C0
#define GL_TEXTURE1                       0x84C1
#define GL_TEXTURE2                       0x84C2
#define GL_TEXTURE3                       0x84C3

#define GL_CLAMP_TO_EDGE                  0x812F
#define GL_MIRRORED_REPEAT                0x8370

extern GLboolean glewExperimental;

/* Function pointer types */
typedef void (APIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint *buffers);
typedef void (APIENTRY * PFNGLBINDBUFFERPROC) (GLenum target, GLuint buffer);
typedef void (APIENTRY * PFNGLBUFFERDATAPROC) (GLenum target, GLsizeiptr size, const void *data, GLenum usage);
typedef void (APIENTRY * PFNGLBUFFERSUBDATAPROC) (GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
typedef void (APIENTRY * PFNGLDELETEBUFFERSPROC) (GLsizei n, const GLuint *buffers);

typedef void (APIENTRY * PFNGLGENVERTEXARRAYSPROC) (GLsizei n, GLuint *arrays);
typedef void (APIENTRY * PFNGLBINDVERTEXARRAYPROC) (GLuint array);
typedef void (APIENTRY * PFNGLDELETEVERTEXARRAYSPROC) (GLsizei n, const GLuint *arrays);

typedef void (APIENTRY * PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void (APIENTRY * PFNGLDISABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void (APIENTRY * PFNGLVERTEXATTRIBPOINTERPROC) (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer);

typedef GLuint (APIENTRY * PFNGLCREATESHADERPROC) (GLenum type);
typedef void (APIENTRY * PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length);
typedef void (APIENTRY * PFNGLCOMPILESHADERPROC) (GLuint shader);
typedef void (APIENTRY * PFNGLGETSHADERIVPROC) (GLuint shader, GLenum pname, GLint *params);
typedef void (APIENTRY * PFNGLGETSHADERINFOLOGPROC) (GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void (APIENTRY * PFNGLDELETESHADERPROC) (GLuint shader);

typedef GLuint (APIENTRY * PFNGLCREATEPROGRAMPROC) (void);
typedef void (APIENTRY * PFNGLATTACHSHADERPROC) (GLuint program, GLuint shader);
typedef void (APIENTRY * PFNGLLINKPROGRAMPROC) (GLuint program);
typedef void (APIENTRY * PFNGLGETPROGRAMIVPROC) (GLuint program, GLenum pname, GLint *params);
typedef void (APIENTRY * PFNGLGETPROGRAMINFOLOGPROC) (GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void (APIENTRY * PFNGLUSEPROGRAMPROC) (GLuint program);
typedef void (APIENTRY * PFNGLDELETEPROGRAMPROC) (GLuint program);

typedef GLint (APIENTRY * PFNGLGETUNIFORMLOCATIONPROC) (GLuint program, const GLchar *name);
typedef void (APIENTRY * PFNGLUNIFORM1IPROC) (GLint location, GLint v0);
typedef void (APIENTRY * PFNGLUNIFORM1FPROC) (GLint location, GLfloat v0);
typedef void (APIENTRY * PFNGLUNIFORM2FPROC) (GLint location, GLfloat v0, GLfloat v1);
typedef void (APIENTRY * PFNGLUNIFORM3FPROC) (GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
typedef void (APIENTRY * PFNGLUNIFORM4FPROC) (GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
typedef void (APIENTRY * PFNGLUNIFORM3FVPROC) (GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRY * PFNGLUNIFORM4FVPROC) (GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRY * PFNGLUNIFORMMATRIX4FVPROC) (GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);

typedef void (APIENTRY * PFNGLACTIVETEXTUREPROC) (GLenum texture);
typedef void (APIENTRY * PFNGLGENERATEMIPMAPPROC) (GLenum target);

/* Declarations of function pointers */
extern PFNGLGENBUFFERSPROC __glewGenBuffers;
extern PFNGLBINDBUFFERPROC __glewBindBuffer;
extern PFNGLBUFFERDATAPROC __glewBufferData;
extern PFNGLBUFFERSUBDATAPROC __glewBufferSubData;
extern PFNGLDELETEBUFFERSPROC __glewDeleteBuffers;

extern PFNGLGENVERTEXARRAYSPROC __glewGenVertexArrays;
extern PFNGLBINDVERTEXARRAYPROC __glewBindVertexArray;
extern PFNGLDELETEVERTEXARRAYSPROC __glewDeleteVertexArrays;

extern PFNGLENABLEVERTEXATTRIBARRAYPROC __glewEnableVertexAttribArray;
extern PFNGLDISABLEVERTEXATTRIBARRAYPROC __glewDisableVertexAttribArray;
extern PFNGLVERTEXATTRIBPOINTERPROC __glewVertexAttribPointer;

extern PFNGLCREATESHADERPROC __glewCreateShader;
extern PFNGLSHADERSOURCEPROC __glewShaderSource;
extern PFNGLCOMPILESHADERPROC __glewCompileShader;
extern PFNGLGETSHADERIVPROC __glewGetShaderiv;
extern PFNGLGETSHADERINFOLOGPROC __glewGetShaderInfoLog;
extern PFNGLDELETESHADERPROC __glewDeleteShader;

extern PFNGLCREATEPROGRAMPROC __glewCreateProgram;
extern PFNGLATTACHSHADERPROC __glewAttachShader;
extern PFNGLLINKPROGRAMPROC __glewLinkProgram;
extern PFNGLGETPROGRAMIVPROC __glewGetProgramiv;
extern PFNGLGETPROGRAMINFOLOGPROC __glewGetProgramInfoLog;
extern PFNGLUSEPROGRAMPROC __glewUseProgram;
extern PFNGLDELETEPROGRAMPROC __glewDeleteProgram;

extern PFNGLGETUNIFORMLOCATIONPROC __glewGetUniformLocation;
extern PFNGLUNIFORM1IPROC __glewUniform1i;
extern PFNGLUNIFORM1FPROC __glewUniform1f;
extern PFNGLUNIFORM2FPROC __glewUniform2f;
extern PFNGLUNIFORM3FPROC __glewUniform3f;
extern PFNGLUNIFORM4FPROC __glewUniform4f;
extern PFNGLUNIFORM3FVPROC __glewUniform3fv;
extern PFNGLUNIFORM4FVPROC __glewUniform4fv;
extern PFNGLUNIFORMMATRIX4FVPROC __glewUniformMatrix4fv;

extern PFNGLACTIVETEXTUREPROC __glewActiveTexture;
extern PFNGLGENERATEMIPMAPPROC __glewGenerateMipmap;

/* Direct Macro defines */
#define glGenBuffers __glewGenBuffers
#define glBindBuffer __glewBindBuffer
#define glBufferData __glewBufferData
#define glBufferSubData __glewBufferSubData
#define glDeleteBuffers __glewDeleteBuffers

#define glGenVertexArrays __glewGenVertexArrays
#define glBindVertexArray __glewBindVertexArray
#define glDeleteVertexArrays __glewDeleteVertexArrays

#define glEnableVertexAttribArray __glewEnableVertexAttribArray
#define glDisableVertexAttribArray __glewDisableVertexAttribArray
#define glVertexAttribPointer __glewVertexAttribPointer

#define glCreateShader __glewCreateShader
#define glShaderSource __glewShaderSource
#define glCompileShader __glewCompileShader
#define glGetShaderiv __glewGetShaderiv
#define glGetShaderInfoLog __glewGetShaderInfoLog
#define glDeleteShader __glewDeleteShader

#define glCreateProgram __glewCreateProgram
#define glAttachShader __glewAttachShader
#define glLinkProgram __glewLinkProgram
#define glGetProgramiv __glewGetProgramiv
#define glGetProgramInfoLog __glewGetProgramInfoLog
#define glUseProgram __glewUseProgram
#define glDeleteProgram __glewDeleteProgram

#define glGetUniformLocation __glewGetUniformLocation
#define glUniform1i __glewUniform1i
#define glUniform1f __glewUniform1f
#define glUniform2f __glewUniform2f
#define glUniform3f __glewUniform3f
#define glUniform4f __glewUniform4f
#define glUniform3fv __glewUniform3fv
#define glUniform4fv __glewUniform4fv
#define glUniformMatrix4fv __glewUniformMatrix4fv

#define glActiveTexture __glewActiveTexture
#define glGenerateMipmap __glewGenerateMipmap

GLenum glewInit(void);
const GLubyte* glewGetErrorString(GLenum error);

#ifdef __cplusplus
}
#endif

#endif // __glew_h__
