#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 texture_coords;

out vec2 vo_texture_coords;
out float cc; 
out vec3 _pos;

uniform float hbw;
uniform vec3 offset; 
uniform float fov;
uniform int block; 
uniform float gTime; 
uniform vec3 b_pos;

uniform mat4 mat_rot_x;
uniform mat4 mat_rot_y;
uniform mat4 mat_rot_z;

uniform mat4 mat_rot_x_cam;
uniform mat4 mat_rot_y_cam;
uniform mat4 mat_rot_z_cam;

uniform float water_height; 

void main()
{
	_pos = aPos;
	float wh = water_height; 
	float f_p = 100.0; 
	float n_p = 0.5; 
	float fx = fov * 3.1415 / 180; 
	
	if (block != 5) {
		wh = 1.0f;
	}
	vec4 newpos = ((mat_rot_x)*(mat_rot_y)*(mat_rot_z)*vec4(aPos.x, aPos.y - (1.0-wh), aPos.z, 1.0)); 
	newpos = newpos + vec4(offset, 0.0); 
	newpos = mat_rot_x_cam*mat_rot_y_cam*mat_rot_z_cam*newpos;
	
	if (block == 3) {
		newpos.y += 0.05 * sin((aPos.x+b_pos.x)*(aPos.z+b_pos.y) + gTime*30); 
	}

	if (newpos.z > 0.1 && newpos.z < 50.0) {
		newpos.x = newpos.x/((newpos.z) * tan(fx/2));
		newpos.y = newpos.y/(hbw * (newpos.z) * tan(fx/2)); 
		cc = newpos.z;
		newpos.z = (1/newpos.z - 1/n_p) / (1/f_p - 1/n_p); 
		gl_Position = vec4(newpos.x, newpos.y, newpos.z, newpos.w);
	}else {
		gl_Position = vec4(0.0, 0.0, 0.0, 0.0);
	}
	vo_texture_coords = vec2(texture_coords.x, 1.0 - texture_coords.y); 
}
