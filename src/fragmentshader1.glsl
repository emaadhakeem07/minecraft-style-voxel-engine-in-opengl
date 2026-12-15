#version 330 core

out vec4 Colour;

in vec2 vo_texture_coords; 
in float cc; 
in vec3 _pos; 

uniform sampler2D texture1; 
uniform sampler2D texture_wood; 
uniform sampler2D texture_leaves; 
uniform sampler2D texture_fire; 

uniform float stage; 
uniform int st; 

uniform vec3 colour_identity;
uniform vec3 normal; 

uniform int block; 

const int MAX_LIGHTS = 10; 
uniform vec3 lightPosition[MAX_LIGHTS]; 
uniform vec3 lightColour[MAX_LIGHTS]; 

uniform vec3 s_vertices[7]; 
uniform vec3 s_indices[7]; 

uniform int nLights; 

uniform vec3 b_pos;

void main()
{
    vec3 l = vec3(1/sqrt(2), -1/sqrt(2), 0); 

    float shadow =0.7 + dot(normal, -l)/3;
    // float shadow = gl_FragCoord.z; 
    float light_intensity = 0; 
    for (int i =0 ;i< nLights;i++) {
        if (dot(normalize(lightPosition[i] - b_pos), normal) > 0) {
            light_intensity += dot(normalize(lightPosition[i] - b_pos), normal);
        }
    }
    light_intensity = 0.5 + light_intensity/2; 

    if (block == 1) {
        Colour = texture(texture1, vo_texture_coords);
    }else if(block == 2) {
        Colour = texture(texture_wood, vo_texture_coords); 
    }else if (block == 3) {
        Colour = texture(texture_leaves, vo_texture_coords); 
    }else if (block == 4) {
        Colour = vec4(1.0,0.0, 0.0, 0.4); 
    }else if (block == 5) {
        Colour = vec4(0.0, 0.7, 1.0, 0.6);
    }

    Colour = vec4(Colour.xyz * shadow, Colour.w); 
    
    if (st == 1 && block != 5 && block != 4) {
        vec4 nextCol = texture(texture_fire, vo_texture_coords); 
        if (!(nextCol.x == 0.0 && nextCol.y == 0.0 && nextCol.z == 0.0)) {
            Colour = nextCol;
        }
    }
}