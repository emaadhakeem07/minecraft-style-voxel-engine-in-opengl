#version 330 core

layout (location = 0) in vec3 aPos; 

uniform float hbw; 

void main () {
    vec4 newpos = vec4(hbw * aPos.x / 100, aPos.y/100, aPos.z, 1.0);
    gl_Position = newpos;  
}