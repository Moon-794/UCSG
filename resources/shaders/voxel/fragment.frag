#version 460 core
out vec4 FragColor;

in vec2 tColor;

void main()
{
    vec4 color = vec4(tColor, 1, 1);
    FragColor = color;
}