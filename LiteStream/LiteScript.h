#pragma once
#include "LiteStream.h"
#include <sol/sol.hpp>

namespace lst::Script {

    inline void bindEngine(sol::state& lua) {

        lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string);


        lua.set_function("litePrint", &lst::printf);
        lua.set_function("loadFile", &lst::loadFile);

        lua.set_function("liteEnable", &lst::Window::liteEnable);
        lua.set_function("createWindow", &lst::Window::createWindow);
        lua.set_function("WindowShouldClose", &lst::Window::WindowShouldClose);
        lua.set_function("beginFrame", &lst::Window::beginFrame);
        lua.set_function("endFrame", &lst::Window::endFrame);
        lua.set_function("clear", &lst::Window::clear);
        lua.set_function("Update", &lst::Window::Update);
        lua.set_function("getFPS", &lst::Window::getFPS);
        lua.set_function("getDeltaTime", &lst::Window::getDeltaTime);
        lua.set_function("isKeyPressed", &lst::Window::isKeyPressed);


        lua["LITE_RESIABLE"] = lst::Window::LITE_RESIABLE;
        lua["LITE_LINIAR_COLOR"] = lst::Window::LITE_LINIAR_COLOR;
        lua["LITE_MAXIMALE_HERTZ"] = lst::Window::LITE_MAXIMALE_HERTZ;
        lua["LITE_FPS_TITLE"] = lst::Window::LITE_FPS_TITLE;

        lua["KEY_W"] = GLFW_KEY_W;
        lua["KEY_A"] = GLFW_KEY_A;
        lua["KEY_S"] = GLFW_KEY_S;
        lua["KEY_D"] = GLFW_KEY_D;
        lua["KEY_SPACE"] = GLFW_KEY_SPACE;
        lua["KEY_ESCAPE"] = GLFW_KEY_ESCAPE;
        lua["KEY_UP"] = GLFW_KEY_UP;
        lua["KEY_DOWN"] = GLFW_KEY_DOWN;
        lua["KEY_LEFT"] = GLFW_KEY_LEFT;
        lua["KEY_RIGHT"] = GLFW_KEY_RIGHT;

        lua.new_usertype<lst::Window::texture>("Texture",
            "ID", &lst::Window::texture::ID,
            "width", &lst::Window::texture::widht,  
            "height", &lst::Window::texture::height,
            "nrChannels", &lst::Window::texture::nrChannels,
            "load", &lst::Window::texture::load,
            "bind", &lst::Window::texture::bind
        );

        lua.new_usertype<lst::Window::Shader>("Shader",
            "VBO", &lst::Window::Shader::VBO,
            "VAO", &lst::Window::Shader::VAO,
            "vertexCount", &lst::Window::Shader::vertexCount,
            "ShaderProgram", &lst::Window::Shader::ShaderProgram,
            "createShader", &lst::Window::Shader::createShader,
            "renderShader", &lst::Window::Shader::renderShader,
            "createSmartShader", &lst::Window::Shader::createSmartShader,
            "createMAshader", &lst::Window::Shader::createMAshader,
            "setShaderValue1a", &lst::Window::Shader::setShaderValue1a,
            "setShaderValue2a", &lst::Window::Shader::setShaderValue2a,
            "setShaderValue2v", &lst::Window::Shader::setShaderValue2v,
            "setShaderValue3a", &lst::Window::Shader::setShaderValue3a,
            "setShaderValue3v", &lst::Window::Shader::setShaderValue3v
        );
    }
}
