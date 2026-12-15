#version 330 core

out vec4 Colour; 

uniform int stage; 

void main () {
	if (stage == 0) {
		Colour = vec4(0.6, 0.6, 0.0, 1.0); 
	}else {
		if (stage == 1) Colour = vec4(0.0, 0.0, 0.0, 1.0); 
		if (stage == 2) Colour = vec4(0.0, 0.0, 1.0, 1.0); 
	}
}