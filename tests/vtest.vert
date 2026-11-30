#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 ourColor;

uniform vec2 offSet;
uniform vec2 WindowSize;

void main() {
    vec2 PixelPos = aPos.xy + offSet;

    vec2 ndc = (PixelPos / WindowSize) * 2.0 - 1.0;
    ndc.y = -ndc.y;

    gl_Position = vec4(ndc, aPos.z, 1.0f);
    ourColor = aColor;
}