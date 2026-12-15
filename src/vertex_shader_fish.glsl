#version 330 core

layout (location = 0) in vec3 aPos;

uniform float hbw;
uniform float fov;

uniform vec3 offset; 

uniform mat4 mat_rot_x;
uniform mat4 mat_rot_y;
uniform mat4 mat_rot_z;

uniform mat4 mat_rot_x_cam;
uniform mat4 mat_rot_y_cam;
uniform mat4 mat_rot_z_cam;

uniform int stage; 

void main()
{
	float scale = 1.0; 
	if (stage == 1 || stage == 2) {
		scale = 1.4; 
	}

	float f_p = 100.0; 
	float n_p = 0.5; 
	float fx = fov * 3.1415 / 180; 

	vec4 newpos = ((mat_rot_x)*(mat_rot_y)*(mat_rot_z)*vec4((aPos.x) * scale, aPos.y * scale, aPos.z * scale, 1.0)); 
	newpos = newpos + vec4(offset, 0.0); 
	newpos = mat_rot_x_cam*mat_rot_y_cam*mat_rot_z_cam*newpos;

	if (newpos.z > 0.1 && newpos.z < 50.0) {
		newpos.x = newpos.x/((newpos.z) * tan(fx/2));
		newpos.y = newpos.y/(hbw * (newpos.z) * tan(fx/2)); 
		newpos.z = (1/newpos.z - 1/n_p) / (1/f_p - 1/n_p); 
		gl_Position = vec4(newpos.x, newpos.y, newpos.z, newpos.w);
	}else {
		gl_Position = vec4(0.0, 0.0, 0.0, 0.0);
	}
}
