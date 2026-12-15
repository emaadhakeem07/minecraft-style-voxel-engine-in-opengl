#ifndef H_FISH
#define H_FISH

#include "glad.h"

float fish_vertices[] = {
	-0.25f, 0.0f, 0.0f, 
	0.0f, 0.174, 0.0f, 
	0.0f, -0.087f, -0.15f,
	0.0f, -0.087f, 0.15f,
	0.5f, 0.0f, 0.0f, 
	0.75f, 0.14f, 0.0f, 
	0.75f, -0.14f, 0.0f
}; 

int fish_indices[] = {
	0, 1, 2,
	0, 1, 3,
	0, 2, 3, 
	4, 1, 2, 
	4, 2, 3, 
	4, 1, 3, 
	4, 5, 6
};

unsigned int fvao, fvbo, febo; 
void fish_setup() {
	glGenVertexArrays(1, &fvao); 
    glGenBuffers(1, &fvbo); 
    glBindVertexArray(fvao);
    glBindBuffer(GL_ARRAY_BUFFER, fvbo); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(fish_vertices), fish_vertices, GL_STATIC_DRAW);
    glGenBuffers(1, &febo); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, febo); 
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(fish_indices), fish_indices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0); 

    glBindVertexArray(0);
}

void create_shadow_map(Shader projected_shadow_shader) {
	glUseProgram(projected_shadow_shader.ID); 
	for (int i = 0;i < 21;i+=3) {
		char name[] = "s_vertices[00]";
		name[11] = '0' + (i/3)/10; 
		name[12] = '0' + (i/3)%10; 
		glUniform3f(glGetUniformLocation(projected_shadow_shader.ID, name), fish_vertices[i], fish_vertices[i+1], fish_vertices[i+2]);
	}
	for (int i = 0;i < 21;i+=3) {
		char name[] = "s_indices[00]"; 
		name[10] = '0' + (i/3)/10; 
		name[11] = '0' + (i/3)%10; 
		glUniform3f(glGetUniformLocation(projected_shadow_shader.ID, name), (float) fish_indices[i], (float) fish_indices[i+1], (float)fish_indices[i+2]);
	}
}

void render_fish(Shader fish_shader, float hbw, float x, float y, float z, float cpx, float cpy, float cpz) {
	glStencilFunc(GL_ALWAYS, 2, 0xFF); 
	glStencilMask(0xFF); 

    glUseProgram(fish_shader.ID);
   	glUniform1i(glGetUniformLocation(fish_shader.ID, "stage"), 0); 
    glUniform3f(glGetUniformLocation(fish_shader.ID, "offset"), x-cpx, y-cpy, z-cpz);
    glBindVertexArray(fvao); 
    glDrawElements(GL_TRIANGLES, 21, GL_UNSIGNED_INT, 0); 

    glStencilFunc(GL_EQUAL, 1, 0xFF); 
    glStencilMask(0x00); 

   	glUniform1i(glGetUniformLocation(fish_shader.ID, "stage"), 1); 
   	glDrawElements(GL_TRIANGLES, 21, GL_UNSIGNED_INT, 0); 

   	glStencilFunc(GL_EQUAL, 3, 0xFF); 
   	glStencilMask(0x00); 

   	glUniform1i(glGetUniformLocation(fish_shader.ID, "stage"), 2); 
   	glDrawElements(GL_TRIANGLES, 21, GL_UNSIGNED_INT, 0); 

   	glStencilFunc(GL_ALWAYS, 2, 0xFF);
   	glStencilMask(0xFF); 
}

void end_fish() {
    glDeleteVertexArrays(1, &fvao); 
    glDeleteBuffers(1, &fvbo); 
    glDeleteBuffers(1, &febo);
}

#endif