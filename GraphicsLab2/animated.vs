#version 330 core
layout (location = 0) in vec3 position;
layout (location = 2) in vec2 texCoord;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;

void main()
{
    float freq = 5.0f;
    float strength = 0.5f;

    vec3 offset = strength * vec3(sin(time + position.y * freq), cos(time + position.z * freq), sin(time + position.x * freq));
    gl_Position = projection * view * model * vec4(position + offset, 1.0f);
    TexCoord = vec2(texCoord.x, 1.0 - texCoord.y);
}
