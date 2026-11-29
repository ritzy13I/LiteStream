#include <iostream>
#include "../LiteStream/LiteStream.h"

using namespace lst;

int main() {
    
    std::vector<float> vertices = {
        0.0f,  0.5f, 0.0f,           1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,          0.0f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.0f,           0.0f, 0.0f, 1.0f
    };
    
    Window::liteEnable(Window::LITE_RESIABLE);

    Window::createWindow(800, 800, "window");
    

    Window::Shader shader;

    shader.createMAshader("C:\\Users\\morit\\OneDrive\\Projekte\\Projects\\lib\\tests\\vtest.vert", "C:\\Users\\morit\\OneDrive\\Projekte\\Projects\\lib\\tests\\ftest.frag", vertices, {3, 3});

    while (!Window::WindowShouldClose()) {
        Window::beginFrame();

        Window::clear(0, 0, 0);

        shader.setShaderValue1a("alpha", 1.0f);
        shader.renderShader();

        Window::endFrame();
    }
    return 0;
}
