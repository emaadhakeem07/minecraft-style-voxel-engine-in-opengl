#version 330 core

in vec2 _texCoords; 
in vec2 _pos; 

out vec4 Colour;

uniform sampler2D texture1; 


void main () {
	// const float offset = 1/400.0; 
	// vec2 offsets[9] = vec2[](
    //     vec2(-offset,  offset), // top-left
    //     vec2( 0.0f,    offset), // top-center
    //     vec2( offset,  offset), // top-right
    //     vec2(-offset,  0.0f),   // center-left
    //     vec2( 0.0f,    0.0f),   // center-center
    //     vec2( offset,  0.0f),   // center-right
    //     vec2(-offset, -offset), // bottom-left
    //     vec2( 0.0f,   -offset), // bottom-center
    //     vec2( offset, -offset)  // bottom-right    
    // );

    // float kernel[9] = float[](
	//     7.0 / 64, 8.0 / 64, 7.0 / 64,
	//     9.0 / 64, 4.0 / 64, 9.0 / 64,
	//     7.0 / 64, 8.0 / 64, 7.0 / 64  
	// );

    // vec3 sampleTex[9]; 
    // vec3 _colour = vec3(0, 0, 0); 
    // for (int i = 0;i < 9; i++) {
    // 	sampleTex[i] = texture(texture1, _texCoords + offsets[i]).xyz; 
    // }

    // for (int i = 0;i < 9;i++) {
    // 	_colour += sampleTex[i] * kernel[i]; 
    // }
	// Colour = vec4(_colour, 1.0); 

	vec4 col = texture(texture1, _texCoords); 
    float no = (col.x + col.y + col.z) / 3.0;
    Colour = vec4(col.x, col.y, col.z, col.w);
}