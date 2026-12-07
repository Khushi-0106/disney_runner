#include "GL/glew.h"
#include <stdio.h>

GLboolean glewExperimental = GL_FALSE;

PFNGLGENBUFFERSPROC __glewGenBuffers = NULL;
PFNGLBINDBUFFERPROC __glewBindBuffer = NULL;
PFNGLBUFFERDATAPROC __glewBufferData = NULL;
PFNGLBUFFERSUBDATAPROC __glewBufferSubData = NULL;
PFNGLDELETEBUFFERSPROC __glewDeleteBuffers = NULL;

PFNGLGENVERTEXARRAYSPROC __glewGenVertexArrays = NULL;
PFNGLBINDVERTEXARRAYPROC __glewBindVertexArray = NULL;
PFNGLDELETEVERTEXARRAYSPROC __glewDeleteVertexArrays = NULL;

PFNGLENABLEVERTEXATTRIBARRAYPROC __glewEnableVertexAttribArray = NULL;
PFNGLDISABLEVERTEXATTRIBARRAYPROC __glewDisableVertexAttribArray = NULL;
PFNGLVERTEXATTRIBPOINTERPROC __glewVertexAttribPointer = NULL;

PFNGLCREATESHADERPROC __glewCreateShader = NULL;
PFNGLSHADERSOURCEPROC __glewShaderSource = NULL;
PFNGLCOMPILESHADERPROC __glewCompileShader = NULL;
PFNGLGETSHADERIVPROC __glewGetShaderiv = NULL;
PFNGLGETSHADERINFOLOGPROC __glewGetShaderInfoLog = NULL;
PFNGLDELETESHADERPROC __glewDeleteShader = NULL;

PFNGLCREATEPROGRAMPROC __glewCreateProgram = NULL;
PFNGLATTACHSHADERPROC __glewAttachShader = NULL;
PFNGLLINKPROGRAMPROC __glewLinkProgram = NULL;
PFNGLGETPROGRAMIVPROC __glewGetProgramiv = NULL;
PFNGLGETPROGRAMINFOLOGPROC __glewGetProgramInfoLog = NULL;
PFNGLUSEPROGRAMPROC __glewUseProgram = NULL;
PFNGLDELETEPROGRAMPROC __glewDeleteProgram = NULL;

PFNGLGETUNIFORMLOCATIONPROC __glewGetUniformLocation = NULL;
PFNGLUNIFORM1IPROC __glewUniform1i = NULL;
PFNGLUNIFORM1FPROC __glewUniform1f = NULL;
PFNGLUNIFORM2FPROC __glewUniform2f = NULL;
PFNGLUNIFORM3FPROC __glewUniform3f = NULL;
PFNGLUNIFORM4FPROC __glewUniform4f = NULL;
PFNGLUNIFORM3FVPROC __glewUniform3fv = NULL;
PFNGLUNIFORM4FVPROC __glewUniform4fv = NULL;
PFNGLUNIFORMMATRIX4FVPROC __glewUniformMatrix4fv = NULL;

PFNGLACTIVETEXTUREPROC __glewActiveTexture = NULL;
PFNGLGENERATEMIPMAPPROC __glewGenerateMipmap = NULL;

static void* getProc(const char* name) {
    void* p = (void*)wglGetProcAddress(name);
    if (p == 0 || (p == (void*)0x1) || (p == (void*)0x2) || (p == (void*)0x3) || (p == (void*)-1)) {
        HMODULE module = LoadLibraryA("opengl32.dll");
        p = (void*)GetProcAddress(module, name);
    }
    return p;
}

GLenum glewInit(void) {
    __glewGenBuffers = (PFNGLGENBUFFERSPROC)getProc("glGenBuffers");
    __glewBindBuffer = (PFNGLBINDBUFFERPROC)getProc("glBindBuffer");
    __glewBufferData = (PFNGLBUFFERDATAPROC)getProc("glBufferData");
    __glewBufferSubData = (PFNGLBUFFERSUBDATAPROC)getProc("glBufferSubData");
    __glewDeleteBuffers = (PFNGLDELETEBUFFERSPROC)getProc("glDeleteBuffers");

    __glewGenVertexArrays = (PFNGLGENVERTEXARRAYSPROC)getProc("glGenVertexArrays");
    __glewBindVertexArray = (PFNGLBINDVERTEXARRAYPROC)getProc("glBindVertexArray");
    __glewDeleteVertexArrays = (PFNGLDELETEVERTEXARRAYSPROC)getProc("glDeleteVertexArrays");

    __glewEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)getProc("glEnableVertexAttribArray");
    __glewDisableVertexAttribArray = (PFNGLDISABLEVERTEXATTRIBARRAYPROC)getProc("glDisableVertexAttribArray");
    __glewVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)getProc("glVertexAttribPointer");

    __glewCreateShader = (PFNGLCREATESHADERPROC)getProc("glCreateShader");
    __glewShaderSource = (PFNGLSHADERSOURCEPROC)getProc("glShaderSource");
    __glewCompileShader = (PFNGLCOMPILESHADERPROC)getProc("glCompileShader");
    __glewGetShaderiv = (PFNGLGETSHADERIVPROC)getProc("glGetShaderiv");
    __glewGetShaderInfoLog = (PFNGLGETSHADERINFOLOGPROC)getProc("glGetShaderInfoLog");
    __glewDeleteShader = (PFNGLDELETESHADERPROC)getProc("glDeleteShader");

    __glewCreateProgram = (PFNGLCREATEPROGRAMPROC)getProc("glCreateProgram");
    __glewAttachShader = (PFNGLATTACHSHADERPROC)getProc("glAttachShader");
    __glewLinkProgram = (PFNGLLINKPROGRAMPROC)getProc("glLinkProgram");
    __glewGetProgramiv = (PFNGLGETPROGRAMIVPROC)getProc("glGetProgramiv");
    __glewGetProgramInfoLog = (PFNGLGETPROGRAMINFOLOGPROC)getProc("glGetProgramInfoLog");
    __glewUseProgram = (PFNGLUSEPROGRAMPROC)getProc("glUseProgram");
    __glewDeleteProgram = (PFNGLDELETEPROGRAMPROC)getProc("glDeleteProgram");

    __glewGetUniformLocation = (PFNGLGETUNIFORMLOCATIONPROC)getProc("glGetUniformLocation");
    __glewUniform1i = (PFNGLUNIFORM1IPROC)getProc("glUniform1i");
    __glewUniform1f = (PFNGLUNIFORM1FPROC)getProc("glUniform1f");
    __glewUniform2f = (PFNGLUNIFORM2FPROC)getProc("glUniform2f");
    __glewUniform3f = (PFNGLUNIFORM3FPROC)getProc("glUniform3f");
    __glewUniform4f = (PFNGLUNIFORM4FPROC)getProc("glUniform4f");
    __glewUniform3fv = (PFNGLUNIFORM3FVPROC)getProc("glUniform3fv");
    __glewUniform4fv = (PFNGLUNIFORM4FVPROC)getProc("glUniform4fv");
    __glewUniformMatrix4fv = (PFNGLUNIFORMMATRIX4FVPROC)getProc("glUniformMatrix4fv");

    __glewActiveTexture = (PFNGLACTIVETEXTUREPROC)getProc("glActiveTexture");
    __glewGenerateMipmap = (PFNGLGENERATEMIPMAPPROC)getProc("glGenerateMipmap");

    return GLEW_OK;
}

const GLubyte* glewGetErrorString(GLenum error) {
    if (error == GLEW_OK) return (const GLubyte*)"No error";
    return (const GLubyte*)"GLEW error";
}
