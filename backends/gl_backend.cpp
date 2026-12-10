#include "gl_backend.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <gl/GL.h>
#endif

namespace recomp_suite {

bool Backend_OpenGL_4_5::Init(void* nativeWindow, int width, int height) {
#ifdef _WIN32
    hwnd = nativeWindow;
    HDC dc = GetDC(static_cast<HWND>(nativeWindow));
    if (!dc) return false;
    PIXELFORMATDESCRIPTOR pfd = { sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32 };
    pfd.cDepthBits = 24; pfd.cStencilBits = 8;
    int pf = ChoosePixelFormat(dc, &pfd);
    if (!pf || !SetPixelFormat(dc, pf, &pfd)) return false;
    HGLRC rc = wglCreateContext(dc);
    if (!rc || !wglMakeCurrent(dc, rc)) return false;
    hdc = dc; hglrc = rc;
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    return true;
#else
    (void)nativeWindow; (void)width; (void)height; return false;
#endif
}

void Backend_OpenGL_4_5::BeginFrame(float r, float g, float b, float a) {
#ifdef _WIN32
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#else
    (void)r; (void)g; (void)b; (void)a;
#endif
}

void Backend_OpenGL_4_5::EndFrame() {
#ifdef _WIN32
    if (hdc) SwapBuffers(static_cast<HDC>(hdc));
#endif
}

void Backend_OpenGL_4_5::Shutdown() {
#ifdef _WIN32
    if (hglrc) { wglMakeCurrent(nullptr, nullptr); wglDeleteContext(static_cast<HGLRC>(hglrc)); hglrc = nullptr; }
    if (hwnd && hdc) { ReleaseDC(static_cast<HWND>(hwnd), static_cast<HDC>(hdc)); hdc = nullptr; }
#endif
}

} // namespace recomp_suite
