#version 330 core

layout (location = 0) in vec2 aPos; 
layout (location = 1) in vec2 texCoords; 


uniform float hbw; 
out vec2 _texCoords; 
out vec2 _pos; 

void main () {
	gl_Position = vec4(aPos.x, aPos.y, 0, 1.0); 
	_texCoords = vec2(texCoords.x, 1.0 - texCoords.y); 
	_pos = aPos; 
}